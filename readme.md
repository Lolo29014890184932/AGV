# AGV-NG — ESP32 Firmware

ESP32-basierte Firmware für das Automated Guided Vehicle (AGV) der HTL Braunau.  
Das AGV wird über WLAN per Web-Interface oder REST-API gesteuert.

* **Version:** 1.1.276 
* **Build:** 2026-06-27 
* **Verwendung:** Projekt der HTL Braunau 
* **Entwickler:** Robert Berger, Mario Preishuber

---

## Überblick

| Merkmal | Details |
|---|---|
| Mikrocontroller | ESP32 DevKitC V4 |
| Framework | Arduino / PlatformIO |
| Kommunikation | WLAN (STA / AP-Modus) |
| Steuerung | Web-Interface + REST-API |
| Antrieb | 2× Schrittmotor (links/rechts) |
| Sensoren | ToF Distanzsensor (VL53L0X), Line-Follower, Akkuspannung |
| Aktoren | RGB-LED, Buzzer, PCA9685 PWM-Controller (Servos) |
| Display | I²C LCD 16×2 |
| Bedienung | Rotary Encoder + Taster |

---

## Dokumentation

| Dokument | Inhalt |
|---|---|
| [Installation](doc/installation.md) | PlatformIO-Setup, Firmware flashen, WLAN konfigurieren |
| [Web-Interface](doc/webui.md) | Seiten und Bedienung des Web-Interface |
| [Pinout](doc/pinout.md) | GPIO-Belegung ESP32, PWM-Kanal-Zuordnung |
| [REST-API](doc/restapi.md) | Übersicht der Endpunkte — vollständige Doku: siehe restapi.md |
| [Verbesserungen](doc/improvements.md) | Hardware-Verbesserungsvorschläge (Platinen, Mechanik) |

---

## Schnellstart

1. Repository klonen
2. PlatformIO in VSCode installieren (siehe [Installation](doc/installation.md))
3. `platformio.ini` und `partitions.csv` prüfen
4. Firmware compilieren und auf den ESP32 flashen
5. Data-Folder Image (SPIFFS/LittleFS) hochladen
6. AGV über WLAN erreichen: `http://<hostname>` oder `http://<IP>`

Das AGV kann als **WLAN-Client** (STA) oder als **Access Point** (AP) betrieben werden.  
WLAN-Einstellungen werden im NVS gespeichert und sind über das Web-Interface konfigurierbar.

---

## Web-Interface

Alle Seiten und Bedienhinweise: [doc/webui.md](doc/webui.md)

---

## Projektstruktur

```
AGV-ESP32-Firmware/
├── src/
│   ├── main.cpp
│   ├── agv_config.h          # Pin-Definitionen, Konstanten
│   ├── agv_stepper.*         # Schrittmotor-Steuerung
│   ├── agv_led.*             # RGB-LED
│   ├── agv_buzzer.*          # Buzzer
│   ├── agv_tof.*             # ToF Distanzsensor
│   ├── agv_lineFollower.*    # Linien-Folge-Sensor
│   ├── agv_pwm.*             # PCA9685 PWM
│   ├── agv_wifi.*            # WLAN
│   ├── agv_nvs.*             # NVS (Non-Volatile Storage)
│   ├── agv_web_server.*      # HTTP-Server
│   └── web/
│       ├── gui/              # Web-Interface Seiten
│       └── restapi/          # REST-API Handler
├── doc/                      # Dokumentation
├── data/                     # SPIFFS/LittleFS Inhalt (Web-Assets)
├── partitions.csv
└── platformio.ini
```



---

## Service

AGV-Suche im Schulnetz: https://services01.htl-braunau.at/raspiSearch/
