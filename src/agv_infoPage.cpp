
#include <Arduino.h>
#include "agv_infoPage.h"
#include "agv_version.h"
#include "agv_config.h"
#include "utils/agv_utils.h"
#include "agv_lcdPageMng.h"
#include "agv_esp32.h"
#include "agv_nvs.h"


void __updateDisplayContent();


void task_infoPageController(void *pvParameters)
{
 
    while(1)
    {
        __updateDisplayContent();
        vTaskDelay(pdMS_TO_TICKS(10000));
    }
}


void __updateDisplayContent()
{
    int row = 0;
    
    LCDPage *lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::WELCOME);
    
    if(lcdPage == nullptr)
        return;


    lcdPage->setText(++row,0,"name:");
    lcdPage->setText(row,5,agv_nvs.getString("hostname").c_str());

    lcdPage->setText(++row,0,"FW: ");
    lcdPage->setText(row,4,AGV_VERSION);

    lcdPage->setText(++row,2,AGV_BUILD_TIMESTAMP);   

    lcdPage->setText(++row,0,"FreeRAM:");  
    lcdPage->setInt(row,9,agv_esp32_freeRamMemory(),7);  

    lcdPage->setText(++row,0,"up:");   
    int uptime_min = (int)((millis())/(60000.0));
    lcdPage->setInt(row,6,uptime_min,6);   
    lcdPage->setText(row,13,"min");   

    
}