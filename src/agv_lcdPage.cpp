
#include <Arduino.h>
#include <cstring> // Für memset
#include "agv_lcdPage.h"
#include "utils/agv_utils.h"

/****************************************************************
 *   LCDPage implementations
 * *************************************************************/

LCDPage::LCDPage()
{
    this->m_numOfRows = 0;
    this->m_numOfCols = 0;

    // Serial.println("Default Konstruktor LCDPage: ...");
}

// Implementierung des Konstruktors der Klasse Page
LCDPage::LCDPage(int numOfRows, int numOfCols)
{
    this->m_numOfRows = numOfRows;
    this->m_numOfCols = numOfCols;

    // Array von Zeilen erstellen
    m_rowText = new char *[this->m_numOfRows];

    // Jede Zeile als ein Array von chars der Länge numOfCols + 1 anlegen
    for (int i = 0; i < m_numOfRows; ++i)
    {
        m_rowText[i] = new char[m_numOfCols + 1]; // +1 für Nullterminator

        // Die Zeile mit Leerzeichen initialisieren
        memset(m_rowText[i], ' ', m_numOfCols); // Setzt alle Zeichen auf Leerzeichen
        m_rowText[i][m_numOfCols] = '\0';       // Setzt den Nullterminator am Ende
    }
    // Serial.println("Konstruktor LCDPage: numOfRows, numOfCols... ");
}

// Destruktor, um den dynamisch allokierten Speicher freizugeben
LCDPage::~LCDPage()
{
    for (int i = 0; i < m_numOfRows; ++i)
    {
        delete[] m_rowText[i]; // Freigabe jeder Zeile
    }
    delete[] m_rowText; // Freigabe des Zeilenarrays

    // Serial.println("Destruktor LCDPage");
}

int LCDPage::getNumOfRows()
{
    return this->m_numOfRows;
}

int LCDPage::getNumOfCols()
{
    return this->m_numOfCols;
}

void LCDPage::setHeaderText(const char *text)
{
    this->setText(0, 0, text);
}

void LCDPage::copyLineTextToBuffer(char *lineBuffer, int rowIdx)
{
    for (int i = 0; i < 16; i++)
    {
        lineBuffer[i] = this->m_rowText[rowIdx][i];
    }

    // Setze das letzte Zeichen als Nullterminator
    lineBuffer[16] = '\0';
}

AGV_Status LCDPage::setText(int row, int col, const char *text)
{

    if (row < 0 || row >= this->m_numOfRows ||
        col < 0 || col >= this->m_numOfCols)
        return AGV_WARNING;

    int textLength = __strLen(text);

    if (textLength <= 0) // we have nothing to do
        return AGV_WARNING;

    int charsToCopy = MIN(textLength, this->m_numOfCols - col);

    __strSubStringCopy(text,
                       this->m_rowText[row],
                       col,
                       charsToCopy);

    return AGV_OK;
}

AGV_Status LCDPage::clearLine(int row)
{

    // Überprüfen, ob die Zeile im gültigen Bereich liegt
    if (row < 0 || row >= m_numOfRows)
    {
        return AGV_WARNING; // Zeile außerhalb des gültigen Bereichs
    }

    // Setze alle Zeichen der Zeile auf Leerzeichen und füge am Ende den Nullterminator hinzu
    memset(m_rowText[row], ' ', m_numOfCols);
    m_rowText[row][m_numOfCols] = '\0';

    return AGV_OK; // Erfolgreicher Status
}
AGV_Status LCDPage::clearPage()
{
    // Iteriere über alle Zeilen und lösche jede Zeile
    for (int i = 0; i < m_numOfRows; ++i)
    {
        memset(m_rowText[i], ' ', m_numOfCols);
        m_rowText[i][m_numOfCols] = '\0'; // Nullterminator am Ende setzen
    }

    return AGV_OK; // Erfolgreicher Status
}

AGV_Status LCDPage::setChar(int row, int col, char newChar)
{
    if (row < 0 || row >= this->m_numOfRows ||
        col < 0 || col >= this->m_numOfCols)
        return AGV_WARNING;

    this->m_rowText[row][col] = newChar;

    return AGV_OK;
}

AGV_Status LCDPage::setInt(int row, int col, long number, int numOfFields)
{
    // Überprüfen, ob die Position innerhalb der gültigen Zeilen- und Spaltenanzahl liegt
    if (row < 0 || row >= m_numOfRows || col < 0 || col >= m_numOfCols)
    {
        return AGV_WARNING; // row, col: Außerhalb des gültigen Bereichs
    }

    if (numOfFields <= 0)
    {
        return AGV_WARNING; // numOfFields: Außerhalb des gültigen Bereichs
    }

    // Erzeuge einen Puffer, um die Zahl als String darzustellen
    char buffer[numOfFields + 1];                                  // Annahme: numOfFields ist max. 16
    snprintf(buffer, sizeof(buffer), "%*ld", numOfFields, number); // Rechtsbündig mit Leerzeichen

    setText(row, col, buffer);
    return AGV_OK;
}

AGV_Status LCDPage::setDouble(int row, int col, double number, int numOfFields, int floatPrec)
{
    // Überprüfen, ob die Position innerhalb der gültigen Zeilen- und Spaltenanzahl liegt
    if (row < 0 || row >= m_numOfRows || col < 0 || col >= m_numOfCols)
    {
        return AGV_WARNING; // row, col: Außerhalb des gültigen Bereichs
    }

    if (numOfFields <= 0 || numOfFields > 16)
    {
        return AGV_WARNING; // numOfFields: Außerhalb des gültigen Bereichs
    }

    if (floatPrec <= 0)
    {
        return AGV_WARNING; // floatPrec: Außerhalb des gültigen Bereichs
    }

    // create string of number into tempBuffer
    char tempBuffer[17];
    dtostrf(number, 0, floatPrec, tempBuffer);

    // copy string of number into buffer with numOfFields size
    char buffer[numOfFields + 1]; // Annahme: numOfFields ist max. 16

    int strLen = __strLen(tempBuffer);

    for (int i = 0; i < numOfFields; i++)
        buffer[i] = ' ';
    buffer[numOfFields] = '\0';

    for (int i = 0; i < MIN(numOfFields, strLen); i++)
    {
        buffer[numOfFields - i - 1] = tempBuffer[strLen - i - 1];
    }

    setText(row, col, buffer);
    return AGV_OK;
}