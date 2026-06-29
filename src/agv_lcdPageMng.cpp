
#include "Arduino.h"

#include "agv_globals.h"
#include "agv_config.h"
#include "agv_lcdPageMng.h"
#include <LiquidCrystal_I2C.h>
#include "utils/agv_utils.h"

#define LCD_UPDATE_RATE_MS 100
void __init_Pages();

LCDPageMng *agv_pageManager;
LiquidCrystal_I2C *lcd;

void init_LCD()
{
    lcd = new LiquidCrystal_I2C(
        LCD_I2C_ADDRESS,
        LCD_NUMOFCOLS,
        LCD_NUMOFROWS);

    lcd->init();
    lcd->backlight();
    __init_Pages();
}

void __init_Pages()
{

    agv_pageManager = new LCDPageMng(LCD_NUM_ROWS, LCD_NUM_COLS);

    agv_pageManager->addPage(LCDPageMng::AGV_LCD_Pages::WELCOME, 20);
    agv_pageManager->addPage(LCDPageMng::AGV_LCD_Pages::STEPPER, 20);
    agv_pageManager->addPage(LCDPageMng::AGV_LCD_Pages::NETWORK, 20);
    agv_pageManager->addPage(LCDPageMng::AGV_LCD_Pages::ACCUSENSE, 5);
    agv_pageManager->addPage(LCDPageMng::AGV_LCD_Pages::DEBUG, 10);

    LCDPage *lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::WELCOME);
    lcdPage->setHeaderText("HTL-BRAUNAU AGV ");

    lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::STEPPER);
    lcdPage->setHeaderText("    STEPPER     ");

    lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::NETWORK);
    lcdPage->setHeaderText("    NETWORK     ");

    lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::ACCUSENSE);
    lcdPage->setHeaderText("   ACCUSENSE    ");

    lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::DEBUG);
    lcdPage->setHeaderText("     DEBUG      ");

    agv_pageManager->setActivePage(LCDPageMng::AGV_LCD_Pages::WELCOME);
}

void task_LCDUpdate(void *pvParameters)
{
    char lineBuffer[LCD_NUM_COLS + 1];

    while (1)
    {
        agv_pageManager->getTextForLCDLine(lineBuffer, 0);
        lcd->setCursor(0, 0);
        lcd->print(lineBuffer);

        agv_pageManager->getTextForLCDLine(lineBuffer, 1);
        lcd->setCursor(0, 1);
        lcd->print(lineBuffer);

        vTaskDelay(LCD_UPDATE_RATE_MS / portTICK_PERIOD_MS);
    }
}

/****************************************************************
 *   AGVLCDPageMgr implementations
 * *************************************************************/

void LCDPageMng::getTextForLCDLine(char *lineBuffer, int lcdLineNumber)
{
    LCDPage *activePage = getActivePage();

    if (activePage == nullptr)
    {
        createEmptyLine(lineBuffer);
        return;
    }

    activePage->copyLineTextToBuffer(lineBuffer, this->m_visibleFirstRowIdx+ lcdLineNumber);
}

void LCDPageMng::createEmptyLine(char *lineBuffer)
{
    // Fülle die ersten 16 Zeichen mit Leerzeichen
    for (int i = 0; i < 16; i++)
    {
        lineBuffer[i] = ' ';
    }

    // Setze das letzte Zeichen als Nullterminator
    lineBuffer[16] = '\0';
}

LCDPage *LCDPageMng::getActivePage()
{
    // Überprüfen, ob m_activePageId auf eine gültige Seite verweist
    if (m_activePageId >= 0 && m_activePageId <= getMaxPageID() && m_pages[m_activePageId] != nullptr)
    {
        return m_pages[m_activePageId]; // Zeiger auf die aktive Seite zurückgeben
    }

    // Falls keine gültige aktive Seite gesetzt ist, nullptr zurückgeben
    return nullptr;
}

LCDPageMng::LCDPageMng(int numOfLCDRows, int numOfLCDCols)
{
    this->m_numOfPages = 0; // Initialisiert numOfPages mit 0
    this->m_numOfLCDCols = numOfLCDCols;
    this->m_numOfLCDRows = numOfLCDRows;
    this->m_visibleFirstRowIdx = 0;
    this->m_activePageId = -1; // no page aktiv

    m_pages.resize(getMaxPageID() + 1);
    for (auto &page : m_pages)
    {
        page = nullptr; // Alle Einträge auf nullptr setzen
    }
    // Serial.println("Konstruktor LCDPageMng: numOfLCDRows,numOfLCDCols ...");
}

LCDPageMng::~LCDPageMng()
{
    // Serial.println("Destruktor LCDPageMng:");
}

AGV_Status LCDPageMng::setActivePage(AGV_LCD_Pages pageId)
{
    int index = static_cast<int>(pageId);

    // Überprüfen, ob die Seite existiert
    if (pageExists(pageId))
    {
        m_activePageId = index; // Aktive Seite setzen
        return AGV_OK;          // Erfolgsstatus zurückgeben
    }

    return AGV_ERROR; // Fehlerstatus, da Seite nicht existiert
}

AGV_Status LCDPageMng::oneRowDown()
{
    this->m_visibleFirstRowIdx = MIN(this->m_visibleFirstRowIdx+1, this->getActivePage()->getNumOfRows()-2);
    return AGV_OK; 
}

AGV_Status LCDPageMng::oneRowUp()
{
    this->m_visibleFirstRowIdx = MAX(0, this->m_visibleFirstRowIdx-1);
    return AGV_OK; 
}

AGV_Status LCDPageMng::setNextPageActive()
{
    // Wenn keine Seiten oder nur eine Seite vorhanden ist, bleibt die aktive Seite unverändert
    if (m_numOfPages <= 1)
    {
        return AGV_OK; // Nur eine Seite vorhanden, daher keine Aktion notwendig
    }

    // Index der aktuell aktiven Seite finden
    auto it = std::find(m_pageIdOrder.begin(), m_pageIdOrder.end(), m_activePageId);

    // Falls der Iterator das Ende erreicht oder die aktuelle Seite nicht gefunden wird
    if (it == m_pageIdOrder.end())
    {
        return AGV_ERROR; // Aktive Seite ungültig
    }

    // Finde die nächste Seite in der Reihenfolge
    it++;
    if (it == m_pageIdOrder.end())
    {
        // Wenn wir das Ende der Liste erreicht haben, von vorne beginnen
        it = m_pageIdOrder.begin();
    }

    // Setze die neue Seite aktiv
    m_activePageId = *it;

    // Serial.print("New active PageId: ");
    // Serial.println(m_activePageId);
    this->m_visibleFirstRowIdx = 0;

    return AGV_OK;
}

AGV_Status LCDPageMng::addPage(AGV_LCD_Pages pageId, int numOfRows)
{
    int index = static_cast<int>(pageId);
    if (index > getMaxPageID())
    {
        return AGV_ERROR; // Index außerhalb der Reichweite
    }

    if (pageExists(pageId))
    {
        // Serial.println("addPage: seite gibt es schon...");
        return AGV_ERROR; // Seite existiert bereits
    }

    m_pages[index] = new LCDPage(numOfRows, m_numOfLCDCols); // Seite erstellen
    m_pageIdOrder.push_back(index);
    m_numOfPages++;
    return AGV_OK; // Erfolgreicher Status
}

LCDPage *LCDPageMng::getPage(AGV_LCD_Pages pageID)
{
    int index = static_cast<int>(pageID);

    // Prüfen, ob der Index innerhalb des gültigen Bereichs liegt und ob die Seite existiert
    if (index <= getMaxPageID() && m_pages[index] != nullptr)
    {
        return m_pages[index]; // Zeiger auf die existierende Seite zurückgeben
    }

    // Falls die Seite nicht existiert, nullptr zurückgeben
    return nullptr;
}

int LCDPageMng::getMaxPageID()
{
    return static_cast<int>(AGV_LCD_Pages::PAGE_ID_TERMINATION) - 1;
}

// Hilfsmethode, um zu prüfen, ob eine Seite bereits existiert
bool LCDPageMng::pageExists(AGV_LCD_Pages pageId)
{
    int index = static_cast<int>(pageId);
    return index <= getMaxPageID() && m_pages[index] != nullptr;
}