#ifndef AGVPAGEMANAGER_H
#define AGVPAGEMANAGER_H

#include "agv_lcdPage.h"

#include <string>
#include <vector>
#include <optional>

// Vorwärtsdeklaration der Klasse
class LCDPageMng;

extern LCDPageMng *agv_pageManager;

void init_LCD();
void task_LCDUpdate(void *pvParameters);

class LCDPageMng
{
public:
    // Definition der Seiten-IDs mit enum class und COUNT als letzter Wert
    enum class AGV_LCD_Pages
    {
        WELCOME,
        STEPPER,
        ACCUSENSE,
        NETWORK,
        DEBUG,
        // ****************************
        // user defined pageIds add here
        // ****************************

        // ****************************

        PAGE_ID_TERMINATION // to not remove this element
    };

    LCDPageMng(int numOfLCDRows, int numOfLCDCols);
    ~LCDPageMng();

    AGV_Status addPage(AGV_LCD_Pages pageId, int numOfRows);
    LCDPage *getPage(AGV_LCD_Pages pageID);
    LCDPage *getActivePage();

    bool pageExists(AGV_LCD_Pages pageId);

    AGV_Status setActivePage(AGV_LCD_Pages pageId);
    AGV_Status setNextPageActive();
    AGV_Status oneRowDown();
    AGV_Status oneRowUp();

    void getTextForLCDLine(char *lineBuffer, int lcdLineNumber);

    // // Funktion zum Hinzufügen einer neuen Seite
    // LCDPage* getPage(AGV_LCD_Pages pageID, int numOfRows);

private:
    int m_numOfPages; // pageCount
    int m_numOfLCDRows;
    int m_numOfLCDCols;
    int m_visibleFirstRowIdx;
    int m_activePageId;

    // Array von Seiten
    std::vector<LCDPage *> m_pages;
    std::vector<int> m_pageIdOrder;

    // Funktion, die die maximale AGV_LCD_Pages zurückgibt
    int getMaxPageID();
    void createEmptyLine(char *lineBuffer);
};

#endif
