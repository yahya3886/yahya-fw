#ifndef YAHYA_FW_CONFIG_H
#define YAHYA_FW_CONFIG_H

#include <Arduino.h>

// Ekran Yonu: 1 veya 3
static const int EKRAN_YONU = 1;

// Firmware Bilgileri
static const char* FW_NAME = "Yahya FW";
static const char* FW_VERSION = "1.0.0-beta.4";
static const char* FW_URL = "https://github.com/yahya3886/yahya-fw";

// NVS Ayarlari
static const char* NVS_NAMESPACE = "yahyafw";

// Varsayilan Wi-Fi Bilgileri (NVS'de kayit yoksa kullanilir)
static const char* VARSAYILAN_SSID = "WIFI_ADIN";
static const char* VARSAYILAN_PASS = "WIFI_SIFRE";

// Varsayilan Konum (Istanbul)
static const char* VARSAYILAN_LAT = "41.0082";
static const char* VARSAYILAN_LON = "28.9784";

// Saat Ayarlari (Turkiye UTC+3)
static const char* NTP_SERVER_1 = "pool.ntp.org";
static const char* NTP_SERVER_2 = "time.google.com";
static const char* TZ_INFO = "TRT-3";

// Zamanlama Araliklari (ms)
static const unsigned long HAVA_ARALIGI_MS = 15UL * 60UL * 1000UL;
static const unsigned long NTP_ARALIGI_MS = 30UL * 60UL * 1000UL;
static const unsigned long WIFI_DENEME_ARALIGI_MS = 10UL * 1000UL;
static const unsigned long EKRAN_CIZIM_ARALIGI_MS = 400UL;
static const unsigned long UZUN_BASMA_MS = 800UL;

// Renkler ve Sinirlar
static const uint16_t RENK_MAVI = 0x3D9FFF;
static const int MAX_AG = 8;
static const char* KLAVYE_TUSLARI = "abcdefghijklmnopqrstuvwxyz0123456789.-_@!#<";
static const int KLAVYE_TUS_SAYISI = 42;

#endif
