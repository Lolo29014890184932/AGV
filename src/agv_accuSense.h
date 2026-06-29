#ifndef __AGV_ACCUSENSE_H
#define __AGV_ACCUSENSE_H

#include <Arduino.h>

#define ACCU_SENSE_BUFFER_SIZE 30

#define ACCU_SENSE_PIN 32 // ADC Pin für die Akkuspannungsmessung

// Definition der Struct für die Akkuüberwachung
typedef struct
{
    uint32_t sensingDelay_ms;   // Zeit in Millisekunden zwischen den ADC-Messungen
    const int numSamples;       // Anzahl der Messwerte, die zur Mittelwertbildung verwendet werden
    float voltageGain;          // Gain-Faktor für die Spannungsmessung
    float accuMinVoltage_V;    // Minimale Spannung in Volt
    float accuMaxVoltage_V;    // Maximale Spannung in Volt
    float accuAvgVoltage_V;        // Gemittelte Spannung in Volt
    int adcPin;                 // ADC-Pin
    float vBuffer[ACCU_SENSE_BUFFER_SIZE]; // Array für die letzten N Messwerte
    int currentIndex;           // Index für das Einfügen neuer Messwerte (rollierend)
} agv_accuSensing_t;

// Deklaration der globalen Instanz
extern agv_accuSensing_t agv_accuControl;

// Funktionen
void agv_init_accuSense();
void task_accuSense(void *parameter);



#endif // ACCUSENSE_H