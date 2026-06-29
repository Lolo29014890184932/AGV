/*
 * File: agv_buzzer.h
* Author(s): 
 *       Robert Berger
 * Date: 04.06.2024
 * Description: Header-Datei für die Buzzer-Controller-Funktionalität. 
 *              Diese Datei enthält die Definitionen und Deklarationen 
 *              der Funktionen und Strukturen, die zur Steuerung eines 
 *              Buzzers mit einem ESP32 verwendet werden.
 *
 * Usage:
 *   Diese Header-Datei sollte in einem Projekt inkludiert werden, das 
 *   die Buzzer-Controller-Funktionalität benötigt. Die zugehörige 
 *   Implementierungsdatei ist agv_buzzer.cpp.
 *
 * Example:
 *   #include "agv_buzzer.h"
 *
 *   t.b.d.
 *
 * License:
 *   Diese Software ist urheberrechtlich geschützt. Alle Rechte vorbehalten.
 *   Die Verwendung dieser Software unterliegt den Bedingungen der Creative 
 *   Commons Attribution-NonCommercial-NoDerivatives (CC BY-NC-ND) Lizenz.
 *   Eine Kopie der Lizenzbedingungen finden Sie im Root-Verzeichnis der 
 *   Software.
 */

#ifndef __AGV_BUZZER_H
	#define __AGV_BUZZER_H

	// Constants for buzzer frequency limits
#define BUZZER_MAX_FREQUENCY 2000
#define BUZZER_MIN_FREQUENCY 200

#define BUZZER_MAX_BEEP_FREQUENCY 10.0
#define BUZZER_MIN_BEEP_FREQUENCY 0.1

void agv_initBuzzer();

/**
 * Schaltet den Buzzer aus.
 */
void agv_buzzerOff();

/**
 * Schaltet den Buzzer an und gibt einen Ton mit der angegebenen Frequenz aus.
 *
 * @param toneFrequency_Hz Die Frequenz des Tons in Hertz.
 */
void agv_buzzerOn(unsigned int toneFrequency_Hz);

/**
 * Lässt den Buzzer einmalig für die angegebene Dauer und Frequenz piepen.
 *
 * @param toneFrequency_Hz Die Frequenz des Tons in Hertz.
 * @param duration_ms Die Dauer des Pieptons in Millisekunden.
 */
void agv_buzzerBeepOnce(unsigned int toneFrequency_Hz, unsigned long duration_ms);

/**
 * Lässt den Buzzer endlos für eine bestimmte Zeit in bestimmten Intervallen piepen.
 *
 * @param toneFrequency_Hz Die Frequenz des Tons in Hertz.
 * @param beepFrequency Die Häufigkeit der Pieptöne in Hertz.
 */
void agv_buzzerBeepInfinite(unsigned int toneFrequency_Hz, double beepFrequency);

/**
 * Lässt den Buzzer eine bestimmte Anzahl von Malen mit einer bestimmten Frequenz piepen.
 *
 * @param toneFrequency_Hz Die Frequenz des Tons in Hertz.
 * @param beepFrequency Die Häufigkeit der Pieptöne in Hertz.
 * @param numOfBeeps Die Anzahl der Pieptöne.
 */
void agv_buzzerBeepNTimes(unsigned int toneFrequency_Hz, double beepFrequency, int numOfBeeps);

/* Tasks */
void task_buzzerController(void *pvParameters);

void task_buzzerControllerTest(void *pvParameters);



#endif    