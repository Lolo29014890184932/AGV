
# Inhalt

- [Schritt 1: VSCode als IDE installieren](#schritt-1-vscode-als-ide-installieren)
- [Schritt 2: VSCode Extensions installieren](#schritt-2-vscode-extension-installieren)
  - [Schritt 2.1: PlatformIO](#schritt-21-platformio-extension-für-vscode)
  - [Schritt 2.2: Serial Monitor](#schritt-22-serial-monitor-extension-für-vscode)
- [Schritt 3: Git zur Source-Code-Verwaltung](#schritt-3-git-zur-source-code-verwaltung)
  - [Git Einrichten](#git-einrichten)
- [Schritt 4: Repository klonen](#schritt-4-repository-klonen)
  - [Variante 1: Git-Clone über HTTPS](#schritt-41-variante-1-git-clone-über-https-mit-htl-account)
  - [Variante 2: ZIP-Datei herunterladen](#schritt-42-variante-2-repository-über-zip-datei-herunterladen)
- [Schritt 5: Firmware auf AGV installieren](#schritt-5-firmware-auf-agv-installieren)
  - [Schritt 5.1: Verbindung zum ESP32 herstellen](#schritt-51-verbindung-zum-esp32-herstellen)
  - [Schritt 5.2: Projektverzeichnis mit VSCode öffnen](#schritt-52-projektverzeichnis-mit-vscode-öffnen)
  - [Schritt 5.3: Data-Folder flashen](#schritt-53-data-folder-flashen-web-interface)
  - [Schritt 5.4: Firmware compilieren und flashen](#schritt-54-firmware-compilieren-und-flashen)
- [Schritt 6: Zugriff auf das AGV](#schritt-6-zugriff-auf-das-agv)
  - [AGV im AP-Modus](#agv-ist-im-ap-modus)
  - [AGV im STA-Modus](#agv-ist-im-sta-modus)
- [Schritt 7: WLAN Einstellungen](#schritt-7-wlan-einstellungen)
  - [Ablauf beim Start](#ablauf-beim-start)
  - [AP-Modus](#ap-modus)
  - [Wifi-Konfiguration über das Web-Interface](#wifi-konfiguration-über-das-web-interface)
- [Schritt 8: Debugging](#schritt-8-debugging)
- [Schritt 9: System-Reset](#schritt-9-system-reset)

---

# Schritt 1: **VSCode** als IDE installieren

Achte darauf, dass die aktuelle Version von VSCode installiert ist.

URL: https://code.visualstudio.com/


<img src="./img/vscode_install.png" width="600">


# Schritt 2: **VSCode** Extension installieren

## Schritt 2.1: **PlatformIO** Extension für VSCode


<img src="./img/vscode_install_platformio.png" width="600">


Wenn PlatformIO installiert ist, sollte das PlatformIO-Symbol (Alien) in der linken Leiste sichtbar sein.


<img src="./img/vscode_platformio_available.png" width="300">



## Schritt 2.2: **Serial Monitor** Extension für VSCode

<img src="./img/vscode_serialMonitor.png" width="600">

Wenn Serial Monitor installiert ist, sollte die Serial Monitor Tab im Terminalbereich sichtbar sein.


<img src="./img/vscode_serialMonitor_available.png" width="500">




# Schritt 3: **Git** zur Source-Code-Verwaltung

Installiere Git, um das Repository zu klonen und die Firmware zu verwalten.
* Windows: https://git-scm.com/download/win
* Linux: https://git-scm.com/download/linux
* Mac: https://git-scm.com/download/mac


## Git Einrichten 

Damit man mit Git für ein Repository einen Commit erstellen kann, müssen 2 Parameter gesetzt werden:

Setze deinen Namen und deine E-Mail-Adresse ein und führe die folgenden Befehle in der Kommandozeile aus:

```bash
git config --global user.name "Dein Name"
git config --global user.email "Deine E-Mail-Adresse"
```




---


# Schritt 4: Repository klonen

Die aktuelle Firmware ist auf dem HTL-Gitea Server verfügbar.

**URL:** https://git.htl-braunau.at/

Dort kannst du dich mit deinem HTL-Account anmelden und das Repository klonen.
 * Username: <HTL-Account>
 * Password: <HTL-Account-Passwort>


> [!WARNING]
> Keine E-Mail-Adresse verwenden!

Das Repository hat folgende URL:

**URL:** https://git.htl-braunau.at/Robert.Berger/AGV-ESP32-Firmware


---

## Schritt 4.1: **Variante 1:** Git-Clone über HTTPS (mit HTL-Account):

```bash
git clone https://git.htl-braunau.at/Robert.Berger/AGV-ESP32-Firmware.git
```

<img src="./img/git_repo_url_1.png" width="600">


---

## Schritt 4.2: **Variante 2:** Repository über ZIP-Datei herunterladen

---

ZIP-Datei herunterladen und entpacken:


<img src="./img/git_repo_zip.png" width="600">




# Schritt 5: Firmware auf AGV installieren

Die Firmware wird auf dem ESP32-Controller des AGVs installiert.
Dies erfolgt in 2 Schritten:
   * Firmware flashen
   * Data-Folder flashen (Web-Interface)

## Schritt 5.1: Verbindung zum ESP32 herstellen

Verbinde den ESP32 per USB mit deinem Computer.


**Überprüfe, ob der ESP32 erkannt wird:**

* Windows: Geräte-Manager → Anschlüsse mit COMxx muss sichtbar sein
   * Wenn der ESP32 nicht erkannt wird, installiere die Treiber für den USB-Serial-Chip (CP210x oder CH340)
* Linux: `ls /dev/ttyUSB*` oder `ls /dev/ttyACM*`
* MAC: `ls /dev/cu.*` oder `ls /dev/tty.*`


## Schritt 5.2: Projektverzeichnis mit VSCode öffnen

Öffne das Projektverzeichnis in VSCode, in dem sich die `platformio.ini` befindet.

* In VSCode: **File** → **Open Folder** → Wähle das Projektverzeichnis aus 
   * Wenn das Projektverzeichnis geöffnet ist, muss in der Statusleiste der Compile und Upload-Button sichtbar sein.

* Wähle das richtige Interface für die Programmierung aus (z.B. `COM3` unter Windows oder `/dev/ttyUSB0` unter Linux/MAC). Unten in der Statusleiste einstellen.



<img src="./img/project_pio_basic.png" width="600">


## Schritt 5.3: Data-Folder flashen (Web-Interface)

Das Web-Interface liegt als statische Dateien im `data/`-Ordner (SPIFFS/LittleFS). Daher muss dieser Ordner auf den ESP32 geflasht werden, damit das Web-Interface verfügbar ist.

- PIO Alien Icon klicken
- Project Tasks anzeigen lassen.
- Unter Punkt "Platform" Build Filesystem Image auswählen und ausführen. Baut das SPIFFS/LittleFS Image.
- Upload nun mit dem Punkt "Upload Filesystem Image" ausführen. Damit wird das SPIFFS/LittleFS Image auf den ESP32 geflasht. Dies dauert einige Sekunden.
- Wenn es erfolgreich war, sollte die Meldung "Success" erscheinen.



<img src="./img/project_pio_flashDataFolder.png" width="600">

> [!WARNING]
> Ohne diesen Schritt ist das Web-Interface nicht verfügbar. Immer wenn sich etwas am Web-Interface ändert, muss der Data-Folder neu geflasht werden. Wenn sich nur der Code ändert, reicht es, die Firmware zu flashen.


## Schritt 5.4: Firmware compilieren und flashen

* ESP32 per USB verbinden
* In PlatformIO den Build-Button klicken.
* Danach den Upload-Button klicken, um die Firmware auf den ESP32 zu flashen.
* Erfolgreiches Flashen wird mit der Meldung "Success" angezeigt.

<img src="./img/project_pio_uploadCode.png" width="600">

---


## Schritt 6: Zugriff auf das AGV

Das AGV hat ein Web-Interface und eine REST-API, die über das Netzwerk erreichbar sind.

### AGV ist im AP-Modus
- Endgerät (PC, Smartphone, Tablet) mit dem WLAN des AGVs verbinden
- WLAN-Name (SSID) und Passwort sind am LCD-Display des AGVs ablesbar
- Web-Interface: `http://192.168.4.1`
   - IP-Adresse wird auch am LCD-Display des AGVs angezeigt


### AGV ist im STA-Modus
- Endgerät (PC, Smartphone, Tablet) mit dem WLAN verbinden
- IP-Adresse des AGVs herausfinden:
   - Variante 1: IP-Adresse wird am LCD-Display des AGVs angezeigt
   - Variante 2: Befindet sich das AGV in einem WLAN mit Internetzugang, meldet das AGV seine IP-Adresse an den Service unter https://services01.htl-braunau.at/raspiSearch/


<img src="./img/raspisearch.png" width="600">

---


# Schritt 7: WLAN Einstellungen

## Wie arbeitet der WLAN-Modus des AGVs?

Das AGV unterstützt zwei WLAN-Modi:

| Modus | Beschreibung |
|---|---|
| **STA** (Station) | AGV verbindet sich mit einem bestehenden WLAN |
| **AP** (Access Point) | AGV spannt ein eigenes WLAN auf |

WLAN-Einstellungen können über das Web-Interface unter `/settings.wifi` geändert werden.  
Die Einstellungen werden im NVS (Non-Volatile Storage) des ESP32 gespeichert.

## Ablauf beim Start

Beim Booten liest das AGV den konfigurierten Modus aus dem NVS (`wifi.mode`) und versucht, eine Verbindung herzustellen:

```
Boot
 │
 ├── Modus = "ap"
 │    └── Startet eigenen Access Point → fertig
 │
 └── Modus = "wifi-01" oder "wifi-02"  (STA-Modus)
      ├── Verbindungsversuch für max. 30 Sekunden
      ├── Verbunden → fertig
      └── Timeout → automatischer Fallback auf AP-Modus → fertig
```

Im STA-Modus sind zwei Netzwerke vorkonfiguriert:

| Slot | Standard-SSID | Hinweis |
|---|---|---|
| `wifi-01` | `HTL-Braunau-IOT` | Schulnetz |
| `wifi-02` | `ssid2` | Lokaler Router (Standard) |

Schlägt die STA-Verbindung nach 30 Sekunden fehl, wechselt das AGV **automatisch in den AP-Modus** und speichert diesen Modus im NVS. Beim nächsten Boot startet es direkt als Access Point.

## AP-Modus

Im AP-Modus erzeugt das AGV beim ersten Start zufällig:
- **SSID:** `agv_` + 6 zufällige Zeichen (z.B. `agv_k3mX9q`)
- **Passwort:** 8–10 zufällige Zeichen
- **Kanal:** zufällig zwischen 1 und 11

SSID und Passwort sind am **LCD-Display** des AGVs ablesbar und bleiben nach dem ersten Start im NVS gespeichert.

Das AGV ist im AP-Modus unter der IP-Adresse `  
    
   URL: http://192.168.4.1 

erreichbar.

## Wifi-Konfiguration über das Web-Interface

* Web-Interface über die IP-Adresse des AGVs aufrufen (z.B. http://192.168.4.1 im AP-Modus)
* Klicken auf Settings Center → Wifi-Settings

<img src="./img/settings_wifi_main.png" width="600">

Dort sind 4 Tabs verfügbar:

* **Wifi Mode:** Hier wählt man, welcher WLAN-Modus beim nächsten Boot gestartet werden soll (STA oder AP)
    * Einstellung ändern → **Save** klicken → Neustart des AGVs mit dem Restart-Button rechts oben klicken
* **AP Settings:** Hier können die Einstellungen für den AP-Modus angepasst werden
    * Hinweis: Hier steht zu Beginn eine zufällige SSID und ein zufälliges Passwort. Diese können geändert werden.
    * SSID und Passwort ändern → **Save** klicken → Neustart des AGVs mit dem Restart-Button rechts oben klicken
* **Wifi-01 Settings:** Hier können die Einstellungen für das erste WLAN (STA-Modus) angepasst werden
    * SSID und Passwort ändern → **Save** klicken → Neustart des AGVs mit dem Restart-Button rechts oben klicken
* **Wifi-02 Settings:** Hier können die Einstellungen für das zweite WLAN (STA-Modus) angepasst werden
    * SSID und Passwort ändern → **Save** klicken → Neustart des AGVs mit dem Restart-Button rechts oben klicken


> [!WARNING]
> Die geänderten Einstellungen werden erst nach einem Neustart des AGVs übernommen. Daher immer den Restart-Button rechts oben klicken.


---

# Schritt 8: Stepper-Hardware kontrollieren

Bevor man die erste Fahrt mit dem AGV macht, muss die Stepper-Hardware überprüft werden.

Auf den beiden Platinen (jeder Stepper hat eine eigene Platine) befinden sich jeweils 3 Jumper.
Diese stellen für den Stepper Motor das Micro-Stepping ein.

Kontrolliere, ob die Jumper so wie im Bild dargestellt sind, und korrigiere ggf. die Jumper-Settings.



<img src="./img/stepper_jumper_settings.png" width="600">




---

# Schritt 9: Debugging

- **Serial Monitor** in VSCode/PlatformIO öffnen
- Baudrate: `115200`
- Logs des AGV werden über UART ausgegeben


---

# Schritt 10: System-Reset

Der System-Reset setzt das AGV auf die Werkseinstellungen zurück.

**Vorgehensweise:**

* (1) Halte den Reset-Taster auf dem Controller-Board dauerhaft gedrückt 
* (2) Zusätzlich klicke dann kurz den Reset-Taster auf dem ESP32. 
    * Also 1. Button weiter gedrückt halten, 2. Button kurz drücken und wieder loslassen.
    * Das AGV beginnt nun mindestens 5 Sekunden zu blinken und startet danach neu.
    * Wenn die LED nicht mehr blinkt, ist der Reset abgeschlossen und das AGV wurde auf die Werkseinstellungen zurückgesetzt.
    * Lässt an den 1. Button vorher los, wird der Reset abgebrochen und das AGV startet normal.
    
<img src="./img/system_reset.png" width="600">



