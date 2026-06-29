

# ToDo's


## Verbesserungsideen für die Hardware

* Versorgung über Labornetzgerät oder externem Netzteil beim Entwickleln und
   Batteriemodus nur wenn man die AGV-Funktionen dann testet.

* Motortreiberplatinen: Entfernen EN=HIGH, defaultmässig soll der Motor ausgeschaltet sein. 
   (Energiesparen)

## Software für die Hardware

* LCD Page Mananger einbauen
    * Pages: WelcomePage, ESP-SystemInfo, TaskInfo, StepperInfo, AkkuInfo, DebugInfo,....

## Web-Frontend, RestAPI

* Wifi-Manager als eigenes Modul



### DEV View 
* SystemInfos auf dem Web-Frontend
   * SpeicherInfo via Web-Frontend ausgeben
      * Gesamtspeicher
      * Free heap
      * PSRAM

   * ESP32 Info via Web-Frontend ausgeben
      * chip-Typ
      * Modules (Wifi, ....)
      * ESP32 Chip model
      * CPU frequency
      * Chip features
         * WiFi, Bluetooth LE, Embedded Flash,....
         

   * TaskInfo: 
      * Welche Task laufen
      * CPU-usage, ram-usage, stack-size (max)...

   * PartitionInfo: 
      * Name: app0
      * Type: 0
      * Subtype: 16
      * Address: 0x00010000
      * Size: 2097152 bytes
      * Encrypted: No

   * NVS als Key-Value-Store mit Namespace
      * alle Key + Values ausgeben.