# Verbesserungsvorschläge Hardware

* Display - Selbstsichernde M3 Muttern verbauen oder verkleben
* I2C PWM-Chip auf die Platine setzen
* ESP32 nach hinten versetzen, um den USB-Programmieranschluss besser zugänglich zu machen
* Beschriftung der Pins verbessern
* Accu-Sense: Was ist dafür erforderlich? I2C-ADC, wie viele Kanäle?
* Mess-Pins für Oszilloskop, I2C
* I2C-Port-Expander erforderlich?
* Dimming der LEDs mit PWM: Könnte auch über den PCA9685 realisiert werden
* Verschieben von ESP32-Pins:
  * Einige Pins sind durch die aktuelle Verdrahtung bereits belegt (PWM-Generierung)
  * Input-Only-Pins für Eingabefunktionen verwenden (Buttons, eventuell Rotary Encoder)
* Serial- und SPI-Konnektoren fehlen?
* Messpunkte für
    * I2C
* Drehkopf-ControlPanel -> 3D-Druck

**Control-Platine:**
    * Entprellen des Rotary-Encoders? Prellt sehr stark. 
        * Oszi-Prüfung durchführen. 

**Stepper-Platine:**
   * Sub-Stepping Stepper Driver, eventuell über Software einstellbar machen. 
      * Breiterer Stecker erforderlich. 
   * Eventuell 4-Pin-Stecker mit Pitch 2.5mm auch gleich inkludieren,
       damit man auch andere Stepper anstecken kann.
   * Zu klären: Kann man 2 Messpunkte herausführen, damit man den Motorstrom einfach
      einstellen kann.
   * Motor Enable fest auf DISABLE

**Energie-Board:**
  * Jumper für 12V-Bat. Spannung am Rand anordnen. Besserer Zugang dazu.



**Mechanisch:**
* Mehr Löcher auf die Grundplatte machen. 
* 3D-Modell des AGVs erstellen
* Zugänglichkeit der Batterien verbessern. Kann man die Platine hochklappbar machen?

