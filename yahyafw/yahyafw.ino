#include <M5StickCPlus2.h>
#include <WiFi.h>
#include "config.h"
#include "network_time.h"
#include "ui.h"

AgHavaDurumu agDurumu;
UiDurumu uiDurumu;

String serialSatir = "";
unsigned long sonCizim = 0;
unsigned long btnABasilmaBaslangic = 0;
bool btnATakip = false;

void seriKomutlariIsle() {
  while (Serial.available() > 0) {
    char c = Serial.read();
    if (c == '\n' || c == '\r') {
      serialSatir.trim();
      if (serialSatir.length() > 0) {
        if (serialSatir.startsWith("wifi:")) {
          int ilk = serialSatir.indexOf(':');
          int ikinci = serialSatir.indexOf(':', ilk + 1);
          if (ikinci > ilk) {
            String ssid = serialSatir.substring(ilk + 1, ikinci);
            String pass = serialSatir.substring(ikinci + 1);
            wifiBaglantiBaslat(agDurumu, ssid, pass);
            nvsAyarlariKaydet(agDurumu);
            mesajYaz(agDurumu, "WIFI KAYDEDILDI", 2500);
            Serial.println("OK: Wi-Fi ayarlandi ve kaydedildi: " + ssid);
          }
        } else if (serialSatir.startsWith("saat:")) {
          String parca = serialSatir.substring(5);
          int nokta = parca.indexOf(':');
          if (nokta > 0) {
            int h = parca.substring(0, nokta).toInt();
            int m = parca.substring(nokta + 1).toInt();
            manuelSaatAyarla(h, m);
            nvsAyarlariKaydet(agDurumu);
            mesajYaz(agDurumu, "SAAT KAYDEDILDI", 2000);
            Serial.printf("OK: Saat %02d:%02d\n", h, m);
          }
        } else if (serialSatir.startsWith("tarih:")) {
          String parca = serialSatir.substring(6);
          int n1 = parca.indexOf('.');
          int n2 = parca.indexOf('.', n1 + 1);
          if (n1 > 0 && n2 > n1) {
            int g = parca.substring(0, n1).toInt();
            int a = parca.substring(n1 + 1, n2).toInt();
            int y = parca.substring(n2 + 1).toInt();
            manuelTarihAyarla(g, a, y);
            nvsAyarlariKaydet(agDurumu);
            mesajYaz(agDurumu, "TARIH KAYDEDILDI", 2000);
            Serial.printf("OK: Tarih %02d.%02d.%04d\n", g, a, y);
          }
        }
      }
      serialSatir = "";
    } else {
      serialSatir += c;
    }
  }
}

void setup() {
  Serial.begin(115200);
  auto cfg = M5.config();
  StickCP2.begin(cfg);
  StickCP2.Display.setRotation(EKRAN_YONU);
  StickCP2.Display.setTextWrap(false);
  StickCP2.Display.fillScreen(BLACK);

  nvsAyarlariYukle(agDurumu);
  acilisEkraniCiz();

  if (agDurumu.aktifSsid.length() > 0 && agDurumu.aktifSsid != "WIFI_ADIN") {
    WiFi.begin(agDurumu.aktifSsid.c_str(), agDurumu.aktifPass.c_str());
  }
  agDurumu.sonWifiDeneme = millis();

  int deneme = 0;
  while (WiFi.status() != WL_CONNECTED && deneme < 8) {
    delay(250);
    StickCP2.Display.print(".");
    deneme++;
  }

  if (WiFi.status() == WL_CONNECTED) {
    agDurumu.baglantiVar = true;
    saatNtpSenkronizeEt(agDurumu);
    havaDurumuCek(agDurumu);
    agDurumu.sonHavaGuncelleme = millis();
    nvsAyarlariKaydet(agDurumu);
  }

  bruceGecis(WHITE);
  anaEkranCiz(agDurumu);
}

void loop() {
  StickCP2.update();
  seriKomutlariIsle();
  arkaPlanAgDongusu(agDurumu);

  if (uiDurumu.aktif == EKRAN_WIFI_LISTE) {
    if (StickCP2.BtnB.wasPressed() && uiDurumu.bulunanAgSayisi > 0) {
      uiDurumu.seciliAgIndex = (uiDurumu.seciliAgIndex + 1) % uiDurumu.bulunanAgSayisi;
      wifiListeEkranCiz(uiDurumu);
    }
    if (StickCP2.BtnA.wasPressed()) {
      if (uiDurumu.bulunanAgSayisi > 0) {
        uiDurumu.secilenSsid = uiDurumu.tarananAglar[uiDurumu.seciliAgIndex];
        uiDurumu.girilenSifre = "";
        uiDurumu.klavyeImlec = 0;
        uiDurumu.aktif = EKRAN_KLAVYE;
        StickCP2.Display.fillScreen(BLACK);
        klavyeEkranCiz(uiDurumu);
      } else {
        uiDurumu.aktif = EKRAN_ANA;
        StickCP2.Display.fillScreen(BLACK);
        anaEkranCiz(agDurumu);
      }
    }
    delay(60);
    return;
  }

  if (uiDurumu.aktif == EKRAN_KLAVYE) {
    if (StickCP2.BtnB.wasPressed()) {
      uiDurumu.klavyeImlec = (uiDurumu.klavyeImlec + 1) % KLAVYE_TUS_SAYISI;
      klavyeEkranCiz(uiDurumu);
    }
    if (StickCP2.BtnA.wasPressed()) {
      char tus = KLAVYE_TUSLARI[uiDurumu.klavyeImlec];
      if (tus == '<') {
        if (uiDurumu.girilenSifre.length() > 0) {
          uiDurumu.girilenSifre.remove(uiDurumu.girilenSifre.length() - 1);
        }
        klavyeEkranCiz(uiDurumu);
      } else if (tus == '>') {
        StickCP2.Display.fillScreen(BLACK);
        StickCP2.Display.setTextColor(CYAN, BLACK);
        StickCP2.Display.setTextSize(2);
        StickCP2.Display.setCursor(10, 35);
        StickCP2.Display.println("Baglaniliyor...");
        wifiBaglantiBaslat(agDurumu, uiDurumu.secilenSsid, uiDurumu.girilenSifre);
        nvsAyarlariKaydet(agDurumu);
        mesajYaz(agDurumu, "WIFI KAYDEDILDI", 2500);
        delay(1200);
        uiDurumu.aktif = EKRAN_ANA;
        StickCP2.Display.fillScreen(BLACK);
        anaEkranCiz(agDurumu);
      } else {
        uiDurumu.girilenSifre += tus;
        klavyeEkranCiz(uiDurumu);
      }
    }
    delay(60);
    return;
  }

  if (uiDurumu.aktif == EKRAN_HAKKINDA) {
    if (StickCP2.BtnB.wasPressed()) {
      uiDurumu.aktif = EKRAN_ANA;
      bruceGecis(WHITE);
      anaEkranCiz(agDurumu);
      delay(150);
    }
    return;
  }

  if (StickCP2.BtnB.wasPressed()) {
    uiDurumu.aktif = EKRAN_HAKKINDA;
    hakkindaEkranCiz();
    delay(150);
    return;
  }

  if (StickCP2.BtnA.isPressed() && !btnATakip) {
    btnATakip = true;
    btnABasilmaBaslangic = millis();
  }

  if (btnATakip && !StickCP2.BtnA.isPressed()) {
    unsigned long basiliSure = millis() - btnABasilmaBaslangic;
    btnATakip = false;

    if (basiliSure >= UZUN_BASMA_MS) {
      wifiTaraVeListeAc(uiDurumu);
      return;
    } else {
      mesajYaz(agDurumu, "YENILENIYOR...", 2000);
      anaEkranCiz(agDurumu);
      if (WiFi.status() == WL_CONNECTED) {
        saatNtpSenkronizeEt(agDurumu);
        havaDurumuCek(agDurumu);
        agDurumu.sonHavaGuncelleme = millis();
        nvsAyarlariKaydet(agDurumu);
      } else {
        mesajYaz(agDurumu, "WIFI YOK", 2000);
      }
    }
  }

  if (millis() - sonCizim >= EKRAN_CIZIM_ARALIGI_MS) {
    anaEkranCiz(agDurumu);
    sonCizim = millis();
  }
}
