#include "agv_accuSense.h"
#include "agv_lcdPageMng.h"

void __updateDisplayAccuSensing();
void __doSensing();
void __doADCMeasure();
void __calcVoltageValues();

// Globale Instanz der Struct
agv_accuSensing_t agv_accuControl = {
    .sensingDelay_ms = 1000,              // Standardwert für die Verzögerung zwischen den Messungen
    .numSamples = ACCU_SENSE_BUFFER_SIZE, // Standardanzahl der Messwerte zur Mittelwertbildung
    .voltageGain = 10.0,                  // Gain-Faktor
    .accuAvgVoltage_V = 0.0,                 // Initialwert der Spannung
    .adcPin = ACCU_SENSE_PIN,            // ADC-Pin-Nummer
    .vBuffer = {0},                       // Initialisiertes Array
    .currentIndex = 0                     // Startindex
};

void __doSensing();

void __calcVoltageValues();


// Initialisierungsfunktion für den ADC
void agv_init_accuSense()
{
    analogReadResolution(12); // Setzt die Auflösung des ADC auf 12 Bit
    pinMode(agv_accuControl.adcPin, INPUT);

    // fill buffer with values;
    for (int i = 0; i < ACCU_SENSE_BUFFER_SIZE; i++)
        __doADCMeasure();
}

// Der FreeRTOS-Task zur Durchführung der ADC-Messung
void task_accuSense(void *parameter)
{
    while (true)
    {
        __doSensing();
        __updateDisplayAccuSensing();
        vTaskDelay(agv_accuControl.sensingDelay_ms / portTICK_PERIOD_MS);
    }
}

void __doSensing()
{
    __doADCMeasure();

    __calcVoltageValues();

    // // Ausgabe zur Überprüfung
    // Serial.print("Gemittelte Akkuspannung (V): ");
    // Serial.println(agv_accuControl.accuAvgVoltage_V);
}

void __calcVoltageValues()
{
    // Mittelwert der Spannungsmessungen berechnen
    float voltageSum = 0;
    float voltageMin = 100.0;
    float voltageMax = 0.0;
    for (int i = 0; i < agv_accuControl.numSamples; i++)
    {
        voltageSum += agv_accuControl.vBuffer[i];
        voltageMin = min(voltageMin, agv_accuControl.vBuffer[i]);
        voltageMax = max(voltageMax, agv_accuControl.vBuffer[i]);
    }
    agv_accuControl.accuAvgVoltage_V = (voltageSum / agv_accuControl.numSamples) * agv_accuControl.voltageGain;
    agv_accuControl.accuMinVoltage_V = voltageMin;
    agv_accuControl.accuMaxVoltage_V = voltageMax;
}

void __doADCMeasure()
{
    // Aktuellen ADC-Wert lesen und in die Messungen einfügen
    float currentReading = analogRead(agv_accuControl.adcPin);
    float voltage = (currentReading / 4095.0) * 3.3; // Berechnung der Spannung (3.3V Referenz)

    // Rollierend neuen Wert in das Array schreiben
    agv_accuControl.vBuffer[agv_accuControl.currentIndex] = voltage;
    agv_accuControl.currentIndex = (agv_accuControl.currentIndex + 1) % agv_accuControl.numSamples;
}

void __updateDisplayAccuSensing()
{
    LCDPage *lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::ACCUSENSE);

    if (lcdPage == nullptr)
        return;

    int row = 0;
    lcdPage->setText(++row, 0, "V_avg:");
    lcdPage->setDouble(row, 7, (double)agv_accuControl.accuAvgVoltage_V, 5, 2);
    lcdPage->setText(row, 13, "V");


    lcdPage->setText(++row, 0, "V_min:");
    lcdPage->setDouble(row, 7, (double)agv_accuControl.accuMinVoltage_V, 5, 2);
    lcdPage->setText(row, 13, "V");

    lcdPage->setText(++row, 0, "V_max:");
    lcdPage->setDouble(row, 7, (double)agv_accuControl.accuMaxVoltage_V, 5, 2);
    lcdPage->setText(row, 13, "V");

    lcdPage->setText(++row, 0, "t_avg:");
    lcdPage->setDouble(row, 7, agv_accuControl.sensingDelay_ms * ACCU_SENSE_BUFFER_SIZE * 0.001, 5, 2);
    lcdPage->setText(row, 13, "sec");

    
    lcdPage->setText(++row, 0, "N:");
    lcdPage->setInt(row, 7, ACCU_SENSE_BUFFER_SIZE, 5);
    lcdPage->setText(row, 13, "");
}