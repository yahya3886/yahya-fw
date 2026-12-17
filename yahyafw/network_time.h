#ifndef YAHYA_FW_NETWORK_TIME_H
#define YAHYA_FW_NETWORK_TIME_H

#include <M5StickCPlus2.h>
#include <WiFi.h>
#include <HTTPClient.h>
#include <ArduinoJson.h>
#include <Preferences.h>
#include <time.h>
#include "config.h"

struct AgHavaDurumu {
  String aktifSsid = VARSAYILAN_SSID;
  String aktifPass = VARSAYILAN_PASS;
  String latitude = VARSAYILAN_LAT;
  String longitude = VARSAYILAN_LON;

  String sicaklikStr = "--.- C";
  String durumStr = "Veri Yok";
  String sonHavaZamani = "--:--";

  bool baglantiVar = false;
  bool portalVeyaEngelVar = false;

  String anlikMesaj = "";
  unsigned long mesajBitisZamani = 0;

  unsigned long sonHavaGuncelleme = 0;
  unsigned long sonNtpGuncelleme = 0;
  unsigned long sonWifiDeneme = 0;
};

inline void mesajYaz(AgHavaDurumu& st, const String& msg, unsigned long sureMs = 2500) {
  st.anlikMesaj = msg;
  st.mesajBitisZamani = millis() + sureMs;
}

inline String havaKoduMetni(int kod) {
  if (kod == 0) return "Acik";
  if (kod >= 1 && kod <= 3) return "Parcali Bulutlu";
  if (kod == 45 || kod == 48) return "Sisli";
  if (kod >= 51 && kod <= 67) return "Yagmurlu";
  if (kod >= 71 && kod <= 77) return "Karli";
  if (kod >= 80 && kod <= 82) return "Saganak";
  if (kod >= 95) return "Firtinali";
  return "Bilinmiyor";
}

inline void nvsAyarlariKaydet(const AgHavaDurumu& st) {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, false)) return;

  if (st.aktifSsid.length() > 0 && st.aktifSsid != "WIFI_ADIN") {
    prefs.putString("ssid", st.aktifSsid);
    prefs.putString("pass", st.aktifPass);
  }
  prefs.putString("lat", st.latitude);
  prefs.putString("lon", st.longitude);
  prefs.putString("temp", st.sicaklikStr);
  prefs.putString("cond", st.durumStr);
  prefs.putString("wtime", st.sonHavaZamani);

  prefs.end();
}

inline void nvsAyarlariYukle(AgHavaDurumu& st) {
  Preferences prefs;
  if (!prefs.begin(NVS_NAMESPACE, true)) return;

  String kayitliSsid = prefs.getString("ssid", "");
  String kayitliPass = prefs.getString("pass", "");
  if (kayitliSsid.length() > 0 && kayitliSsid != "WIFI_ADIN") {
    st.aktifSsid = kayitliSsid;
    st.aktifPass = kayitliPass;
  }

  st.latitude = prefs.getString("lat", VARSAYILAN_LAT);
  st.longitude = prefs.getString("lon", VARSAYILAN_LON);
  st.sicaklikStr = prefs.getString("temp", "--.- C");
  st.durumStr = prefs.getString("cond", "Veri Yok");
  st.sonHavaZamani = prefs.getString("wtime", "--:--");

  prefs.end();
}

inline void manuelSaatAyarla(int saat, int dakika) {
  if (saat < 0 || saat > 23 || dakika < 0 || dakika > 59) return;
  m5::rtc_time_t t;
  t.hours = saat;
  t.minutes = dakika;
  t.seconds = 0;
  StickCP2.Rtc.setTime(t);
}

inline void manuelTarihAyarla(int gun, int ay, int yil) {
  if (gun < 1 || gun > 31 || ay < 1 || ay > 12 || yil < 2000) return;
  auto cur = StickCP2.Rtc.getDate();
  m5::rtc_date_t d = cur;
  d.date = gun;
  d.month = ay;
  d.year = yil;
  StickCP2.Rtc.setDate(d);
}

inline void wifiBaglantiBaslat(AgHavaDurumu& st, const String& ssid, const String& pass) {
  st.aktifSsid = ssid;
  st.aktifPass = pass;
  st.portalVeyaEngelVar = false;

  WiFi.disconnect();
  delay(100);
  if (st.aktifSsid.length() > 0 && st.aktifSsid != "WIFI_ADIN") {
    WiFi.begin(st.aktifSsid.c_str(), st.aktifPass.c_str());
  }
  st.sonWifiDeneme = millis();
}

inline void saatNtpSenkronizeEt(AgHavaDurumu& st) {
  if (WiFi.status() != WL_CONNECTED) return;

  configTzTime(TZ_INFO, NTP_SERVER_1, NTP_SERVER_2);
  struct tm timeinfo;
  bool gecerliZaman = false;

  for (int i = 0; i < 20; i++) {
    if (getLocalTime(&timeinfo, 400)) {
      if (timeinfo.tm_year >= (2025 - 1900) && timeinfo.tm_hour <= 23 && timeinfo.tm_min <= 59) {
        gecerliZaman = true;
        break;
      }
    }
    delay(200);
  }

  if (gecerliZaman) {
    m5::rtc_date_t dateStruct;
    dateStruct.year = timeinfo.tm_year + 1900;
    dateStruct.month = timeinfo.tm_mon + 1;
    dateStruct.date = timeinfo.tm_mday;
    dateStruct.weekDay = timeinfo.tm_wday;

    m5::rtc_time_t timeStruct;
    timeStruct.hours = timeinfo.tm_hour;
    timeStruct.minutes = timeinfo.tm_min;
    timeStruct.seconds = timeinfo.tm_sec;

    StickCP2.Rtc.setDate(dateStruct);
    StickCP2.Rtc.setTime(timeStruct);
    st.sonNtpGuncelleme = millis();
  }
}

inline void havaDurumuCek(AgHavaDurumu& st) {
  if (WiFi.status() != WL_CONNECTED) return;

  HTTPClient http;
  http.setTimeout(3500);
  String url = "http://api.open-meteo.com/v1/forecast?latitude=" + st.latitude +
               "&longitude=" + st.longitude + "&current_weather=true";

  http.begin(url);
  int httpCode = http.GET();

  if (httpCode == HTTP_CODE_OK) {
    st.portalVeyaEngelVar = false;
    String payload = http.getString();
    JsonDocument doc;
    DeserializationError error = deserializeJson(doc, payload);

    if (!error && !doc["current_weather"].isNull()) {
      float temp = doc["current_weather"]["temperature"];
      int weathercode = doc["current_weather"]["weathercode"];

      st.sicaklikStr = String(temp, 1) + " C";
      st.durumStr = havaKoduMetni(weathercode);

      auto tm = StickCP2.Rtc.getTime();
      char saatBuf[8];
      snprintf(saatBuf, sizeof(saatBuf), "%02d:%02d", tm.hours, tm.minutes);
      st.sonHavaZamani = String(saatBuf);
      nvsAyarlariKaydet(st);
    }
  } else if (httpCode > 0) {
    st.portalVeyaEngelVar = true;
    mesajYaz(st, "AG ENGEL/PORTAL", 3000);
  } else {
    mesajYaz(st, "AG YANIT YOK", 2500);
  }
  http.end();
}

inline void arkaPlanAgDongusu(AgHavaDurumu& st) {
  st.baglantiVar = (WiFi.status() == WL_CONNECTED);

  if (!st.baglantiVar && (millis() - st.sonWifiDeneme >= WIFI_DENEME_ARALIGI_MS)) {
    st.sonWifiDeneme = millis();
    if (st.aktifSsid.length() > 0 && st.aktifSsid != "WIFI_ADIN") {
      WiFi.disconnect();
      WiFi.begin(st.aktifSsid.c_str(), st.aktifPass.c_str());
    }
  }

  static bool oncekiBagli = false;
  st.baglantiVar = (WiFi.status() == WL_CONNECTED);
  if (st.baglantiVar && !oncekiBagli) {
    saatNtpSenkronizeEt(st);
    havaDurumuCek(st);
    st.sonHavaGuncelleme = millis();
  }
  oncekiBagli = st.baglantiVar;

  if (st.baglantiVar && (millis() - st.sonNtpGuncelleme >= NTP_ARALIGI_MS)) {
    saatNtpSenkronizeEt(st);
  }
  if (st.baglantiVar && (millis() - st.sonHavaGuncelleme >= HAVA_ARALIGI_MS)) {
    havaDurumuCek(st);
    st.sonHavaGuncelleme = millis();
  }
}

#endif
