#ifndef YAHYA_FW_UI_H
#define YAHYA_FW_UI_H

#include <M5StickCPlus2.h>
#include <WiFi.h>
#include "config.h"
#include "network_time.h"

enum EkranModu {
  EKRAN_ANA,
  EKRAN_HAKKINDA,
  EKRAN_WIFI_LISTE,
  EKRAN_KLAVYE
};

struct UiDurumu {
  EkranModu aktif = EKRAN_ANA;
  String tarananAglar[MAX_AG];
  int bulunanAgSayisi = 0;
  int seciliAgIndex = 0;

  int klavyeImlec = 0;
  String secilenSsid = "";
  String girilenSifre = "";
};

inline void bruceGecis(uint16_t vurguRengi) {
  int w = StickCP2.Display.width();
  int h = StickCP2.Display.height();

  for (int x = 0; x <= w; x += 24) {
    StickCP2.Display.fillRect(0, 0, x, h, BLACK);
    StickCP2.Display.fillRect(x, 0, 6, h, vurguRengi);
    delay(12);
  }
  StickCP2.Display.fillScreen(BLACK);
}

inline void acilisEkraniCiz() {
  StickCP2.Display.setTextColor(CYAN, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(10, 16);
  StickCP2.Display.println(FW_NAME);

  StickCP2.Display.setTextColor(MAGENTA, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(10, 38);
  StickCP2.Display.println("Ozgur Topluluk // v" + String(FW_VERSION));

  StickCP2.Display.setTextColor(WHITE, BLACK);
  StickCP2.Display.setCursor(10, 56);
  StickCP2.Display.println("Wi-Fi arka planda deneniyor...");
}

inline void wifiSimgesiCiz(int x, int y) {
  StickCP2.Display.fillRect(x, y, 22, 12, BLACK);

  if (WiFi.status() == WL_CONNECTED) {
    int rssi = WiFi.RSSI();
    uint16_t renk = (rssi > -65) ? GREEN : ((rssi > -80) ? YELLOW : ORANGE);
    StickCP2.Display.fillRect(x + 2, y + 8, 3, 3, renk);
    StickCP2.Display.fillRect(x + 7, y + 5, 3, 6, renk);
    StickCP2.Display.fillRect(x + 12, y + 2, 3, 9, (rssi > -75) ? renk : DARKGREY);
  } else {
    StickCP2.Display.fillRect(x + 2, y + 8, 3, 3, DARKGREY);
    StickCP2.Display.fillRect(x + 7, y + 5, 3, 6, DARKGREY);
    StickCP2.Display.fillRect(x + 12, y + 2, 3, 9, DARKGREY);
    StickCP2.Display.drawLine(x + 1, y + 10, x + 16, y + 1, RED);
  }
}

inline void anaEkranCiz(const AgHavaDurumu& ag) {
  StickCP2.Display.setTextWrap(false);

  auto dt = StickCP2.Rtc.getDate();
  auto tm = StickCP2.Rtc.getTime();

  char saatStr[16];
  char tarihStr[24];
  snprintf(saatStr, sizeof(saatStr), "%02d:%02d:%02d", tm.hours, tm.minutes, tm.seconds);
  snprintf(tarihStr, sizeof(tarihStr), "%02d.%02d.%04d", dt.date, dt.month, dt.year);

  StickCP2.Display.fillRect(8, 6, 158, 26, BLACK);
  StickCP2.Display.setTextColor(WHITE, BLACK);
  StickCP2.Display.setTextSize(3);
  StickCP2.Display.setCursor(10, 8);
  StickCP2.Display.print(saatStr);

  StickCP2.Display.fillRect(8, 34, 224, 18, BLACK);
  StickCP2.Display.setTextColor(LIGHTGREY, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(10, 36);
  StickCP2.Display.print(tarihStr);

  wifiSimgesiCiz(170, 10);
  StickCP2.Display.fillRect(194, 10, 42, 14, BLACK);
  int pil = StickCP2.Power.getBatteryLevel();
  StickCP2.Display.setTextColor(GREEN, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(196, 12);
  StickCP2.Display.printf("%%%d", pil);

  StickCP2.Display.drawLine(10, 56, 230, 56, DARKGREY);

  StickCP2.Display.fillRect(8, 60, 224, 26, BLACK);
  StickCP2.Display.setTextColor(CYAN, BLACK);
  StickCP2.Display.setTextSize(3);
  StickCP2.Display.setCursor(10, 62);
  StickCP2.Display.print(ag.sicaklikStr);

  StickCP2.Display.fillRect(8, 88, 224, 18, BLACK);
  StickCP2.Display.setTextColor(YELLOW, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(10, 90);
  String kisaDurum = ag.durumStr;
  if (kisaDurum.length() > 17) kisaDurum = kisaDurum.substring(0, 17);
  StickCP2.Display.print(kisaDurum);

  StickCP2.Display.fillRect(0, 115, 240, 20, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(10, 120);
  StickCP2.Display.setTextColor(RENK_MAVI, BLACK);

  if (ag.anlikMesaj.length() > 0 && millis() < ag.mesajBitisZamani) {
    StickCP2.Display.print(ag.anlikMesaj);
  } else if (ag.baglantiVar && ag.portalVeyaEngelVar) {
    StickCP2.Display.printf("PORTAL (%s)", ag.sonHavaZamani.c_str());
  } else if (ag.baglantiVar) {
    StickCP2.Display.printf("AG OK (%s)", ag.sonHavaZamani.c_str());
  } else {
    StickCP2.Display.printf("OFFLINE (%s)", ag.sonHavaZamani.c_str());
  }

  StickCP2.Display.setTextColor(ORANGE, BLACK);
  StickCP2.Display.setCursor(116, 120);
  StickCP2.Display.print("[A+]:WiFi");

  StickCP2.Display.setTextColor(CYAN, BLACK);
  StickCP2.Display.setCursor(178, 120);
  StickCP2.Display.print("[B]:HKK");
}

inline void hakkindaEkranCiz() {
  bruceGecis(CYAN);

  StickCP2.Display.fillRect(0, 0, 240, 18, DARKGREY);
  StickCP2.Display.setTextColor(BLACK, DARKGREY);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(8, 5);
  StickCP2.Display.print("HAKKINDA // REPO BILGISI");

  StickCP2.Display.setTextColor(CYAN, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(8, 25);
  StickCP2.Display.println(FW_NAME);

  StickCP2.Display.setTextColor(MAGENTA, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(8, 50);
  StickCP2.Display.print("Ozgur Topluluk");

  StickCP2.Display.setTextColor(GREEN, BLACK);
  StickCP2.Display.setCursor(8, 64);
  StickCP2.Display.printf("Surum: v%s", FW_VERSION);

  unsigned long upSn = millis() / 1000;
  StickCP2.Display.setTextColor(LIGHTGREY, BLACK);
  StickCP2.Display.setCursor(8, 78);
  StickCP2.Display.printf("Calisma: %lum %lus", upSn / 60, upSn % 60);

  StickCP2.Display.setTextColor(YELLOW, BLACK);
  StickCP2.Display.setCursor(8, 94);
  StickCP2.Display.println("yahya3886/");
  StickCP2.Display.setCursor(8, 106);
  StickCP2.Display.println("yahya-fw");

  StickCP2.Display.qrcode(FW_URL, 148, 23, 84, 1);

  StickCP2.Display.setTextColor(LIGHTGREY, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(8, 122);
  StickCP2.Display.print("[BtnB] Ana Ekran");
}

inline void wifiListeEkranCiz(const UiDurumu& ui) {
  StickCP2.Display.fillRect(0, 0, 240, 18, DARKGREY);
  StickCP2.Display.setTextColor(BLACK, DARKGREY);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(8, 5);
  StickCP2.Display.print("WIFI SEC [BtnB:Gez | BtnA:Sec]");

  if (ui.bulunanAgSayisi == 0) {
    StickCP2.Display.setTextColor(ORANGE, BLACK);
    StickCP2.Display.setTextSize(2);
    StickCP2.Display.setCursor(14, 48);
    StickCP2.Display.println("Ag bulunamadi");
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(14, 80);
    StickCP2.Display.print("BtnA ile ana ekrana don");
    return;
  }

  int y = 24;
  for (int i = 0; i < ui.bulunanAgSayisi && i < 5; i++) {
    bool secili = (i == ui.seciliAgIndex);
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(8, y);
    if (secili) {
      StickCP2.Display.setTextColor(BLACK, CYAN);
      StickCP2.Display.printf("> %-28s", ui.tarananAglar[i].c_str());
    } else {
      StickCP2.Display.setTextColor(WHITE, BLACK);
      StickCP2.Display.printf("  %-28s", ui.tarananAglar[i].c_str());
    }
    y += 18;
  }
}

inline void wifiTaraVeListeAc(UiDurumu& ui) {
  StickCP2.Display.fillScreen(BLACK);
  StickCP2.Display.setTextColor(CYAN, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(10, 24);
  StickCP2.Display.println("Ag Taraniyor...");

  int n = WiFi.scanNetworks();
  ui.bulunanAgSayisi = 0;
  for (int i = 0; i < n && ui.bulunanAgSayisi < MAX_AG; i++) {
    String ad = WiFi.SSID(i);
    if (ad.length() > 0) {
      ui.tarananAglar[ui.bulunanAgSayisi++] = ad;
    }
  }
  ui.seciliAgIndex = 0;
  ui.aktif = EKRAN_WIFI_LISTE;
  StickCP2.Display.fillScreen(BLACK);
  wifiListeEkranCiz(ui);
}

inline void klavyeEkranCiz(const UiDurumu& ui) {
  StickCP2.Display.fillRect(0, 0, 240, 16, DARKGREY);
  StickCP2.Display.setTextColor(BLACK, DARKGREY);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(6, 4);
  String baslik = "AG: " + ui.secilenSsid;
  if (baslik.length() > 36) baslik = baslik.substring(0, 36);
  StickCP2.Display.print(baslik);

  StickCP2.Display.fillRect(6, 20, 228, 22, BLACK);
  StickCP2.Display.drawRect(6, 20, 228, 22, CYAN);
  StickCP2.Display.setTextColor(YELLOW, BLACK);
  StickCP2.Display.setTextSize(2);
  StickCP2.Display.setCursor(12, 24);
  if (ui.girilenSifre.length() == 0) {
    StickCP2.Display.setTextColor(DARKGREY, BLACK);
    StickCP2.Display.print("(bos sifre)");
  } else {
    String gosterilen = ui.girilenSifre;
    if (gosterilen.length() > 16) {
      gosterilen = gosterilen.substring(gosterilen.length() - 16);
    }
    StickCP2.Display.print(gosterilen);
  }

  int sutunSayisi = 14;
  int kutuW = 16;
  int kutuH = 22;
  int basX = 8;
  int basY = 48;

  for (int i = 0; i < KLAVYE_TUS_SAYISI; i++) {
    int col = i % sutunSayisi;
    int row = i / sutunSayisi;
    int x = basX + col * kutuW;
    int y = basY + row * kutuH;

    char ch = KLAVYE_TUSLARI[i];
    bool secili = (i == ui.klavyeImlec);

    uint16_t fg = WHITE;
    uint16_t bg = BLACK;
    if (ch == '<') fg = ORANGE;
    if (ch == '>') fg = GREEN;

    if (secili) {
      bg = CYAN;
      fg = BLACK;
    }

    StickCP2.Display.fillRect(x, y, kutuW - 1, kutuH - 1, bg);
    StickCP2.Display.setTextColor(fg, bg);
    StickCP2.Display.setTextSize(1);
    StickCP2.Display.setCursor(x + 5, y + 7);
    if (ch == '<') {
      StickCP2.Display.print("S");
    } else if (ch == '>') {
      StickCP2.Display.print("K");
    } else {
      StickCP2.Display.print(ch);
    }
  }

  StickCP2.Display.setTextColor(LIGHTGREY, BLACK);
  StickCP2.Display.setTextSize(1);
  StickCP2.Display.setCursor(8, 122);
  StickCP2.Display.print("BtnB:Gez  BtnA:Bas  S=Sil  K=Baglan");
}

#endif