# Web-Interface

Das Web-Interface ist nach dem Flashen des Data-Folders und dem Source-Code-Upload  über den Browser erreichbar:  

---

## Seiten

| Pfad | Beschreibung |
|---|---|
| `/` | Dashboard / Startseite |
| `/motion` | Fahrt-Steuerung |
| `/joystick` | Joystick-Steuerung |
| `/settings` | Allgemeine Einstellungen |
| `/settings.wifi` | WLAN-Konfiguration |
| `/settings.pwm` | PWM / Servo-Einstellungen |
| `/settings.sensors` | Sensor-Einstellungen |
| `/settings.i2c` | I²C-Scanner |
| `/settings.esp32` | ESP32 Systeminformationen |
| `/settings.partitions` | Flash-Partitionen |
| `/settings.qr` | QR-Code zur Verbindung |

---

## Voraussetzung

Der Data-Folder (SPIFFS/LittleFS) muss auf den ESP32 geflasht sein.  
Ohne diesen Schritt sind die Seiten nicht verfügbar — siehe [Installation](installation.md).
