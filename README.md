# Yahya FW

**M5StickC Plus2** için geliştirilmiş; **NTP + RTC** saat senkronizasyonu, **Open-Meteo** hava durumu, ekran klavyeli Wi-Fi bağlantısı, seri port kontrolü ve **NVS (`Preferences`) üzerinden kalıcı kayıt** yapısına sahip modüler açık kaynak firmware.

> **Not:** Proje henüz **beta geliştirilme aşamasındadır**; özellikler, ekran arayüzü ve Web Flasher akışı aktif olarak geliştirilmekte ve test edilmektedir.

- **Cihaz:** M5StickC Plus2 (ESP32)
- **Sürüm:** `v1.0.0-beta.4` (Aktif Beta Geliştirme)
- **Ana Web Sayfası:** `index.html`
- **Web Flasher:** `web-flasher/index.html`

---

## Özellikler

- **Saat ve Tarih:** NTP (`pool.ntp.org`, `time.google.com`, `TRT-3`) üzerinden otomatik senkronizasyon, dahili RTC kaydı ve seri porttan manuel saat/tarih ayarı.
- **Hava Durumu:** Open-Meteo API üzerinden anlık sıcaklık ve hava durumu kodu çevirisi (varsayılan konum: İstanbul) ve son verinin NVS'de saklanması.
- **Ekran Wi-Fi Tarayıcı ve Klavye:** Cihaz üzerinden ağ tarama, `BtnB` ile gezinme ve `BtnA` ile şifre girerek bağlanma ve ayarları NVS'ye kaydetme.
- **Kalıcı NVS Kayıt:** Wi-Fi bilgileri, konum ve son hava durumu NVS (`Preferences`) üzerinde tutulur; güç kesilse veya cihaz pilsiz yeniden başlasa bile geri yüklenir.
- **Hakkında ve QR Ekranı:** Sürüm bilgisi, çalışma süresi ve depo QR kodu.

---

## Proje Yapısı

```text
yahyafw/
├── yahyafw.ino
├── config.h
├── network_time.h
├── ui.h
├── index.html
├── README.md
└── web-flasher/
    ├── index.html
    └── yahyafw.bin
```

---

## Kurulum ve Derleme (Arduino IDE)

1. `yahyafw` klasörünü aç ve tüm `.ino` ve `.h` dosyalarını aynı klasörde tut.
2. Arduino IDE'de **M5StickCPlus2** ve **ArduinoJson** kütüphanelerinin kurulu olduğundan emin ol.
3. `yahyafw.ino` dosyasını aç, kart olarak **M5StickCPlus2** seç ve **Derle / Yükle** işlemlerini yap.

### Web Flasher İçin `.bin` Hazırlama
1. Arduino IDE'de **Taslak (Sketch)** > **Derlenmiş İkili Dosyayı Dışa Aktar (Export Compiled Binary)** seçeneğine tıkla.
2. Oluşan `yahyafw.ino.merged.bin` dosyasını al, adını `yahyafw.bin` yap ve `web-flasher/yahyafw.bin` olarak yerleştir (`0x0` adresine basılır).

---

## Tuş Kısayolları

| Ekran | Tuş | İşlev |
|---|---|---|
| **Ana Ekran** | `BtnA` (Kısa basma) | Saat (NTP) ve hava durumunu yenile |
| **Ana Ekran** | `BtnA` (Uzun basma, `>= 800 ms`) | Wi-Fi tarama listesini aç |
| **Ana Ekran** | `BtnB` | Hakkında + QR ekranını aç |
| **Wi-Fi Listesi** | `BtnB` / `BtnA` | Ağ seç / şifre klavyesine geç |
| **Ekran Klavyesi** | `BtnB` / `BtnA` | Karakter gez / bas (`S` = Sil, `K` = Bağlan) |
| **Hakkında** | `BtnB` | Ana ekrana dön |

---

## Seri Port Komutları (`115200` baud)

```text
wifi:AG_ADI:SIFRE
saat:21:30
tarih:17.12.2026
```

---

## Web Flasher Kullanımı (`web-flasher/index.html`)

WebSerial API yalnızca **HTTPS** veya **`localhost`** üzerinde çalışır (`file://` üzerinden doğrudan port açılmaz).

1. Repoyu yerel bir sunucu (`python3 -m http.server 8000`) veya **GitHub Pages** üzerinden aç.
2. Chrome, Edge veya Brave tarayıcısından `web-flasher/index.html` sayfasına gir.
3. **Baglan** ile seri portu seç, ardından **yahyafw.bin Flashla** butonuna bas.
