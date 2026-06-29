

#include "agv_esp32.h"

#include <Arduino.h>
#include "esp_system.h"
#include "utils/agv_logging.h"
#include "esp_spi_flash.h"
#include "esp_partition.h"
#include "esp_chip_info.h"
#include "esp_heap_caps.h"

#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "soc/rtc.h"


#include <esp_heap_caps.h>

int agv_esp32_freeRamMemory() {
    // Gibt die Anzahl der freien Bytes im Heap zurück
    return heap_caps_get_free_size(MALLOC_CAP_8BIT);
}

void agv_esp32_print_task_info()
{
    /*

    // Gesamter freier Heap-Speicher
    uint32_t freeHeap = esp_get_free_heap_size();

    // Minimale Heap-Größe, die seit dem Start des Systems verfügbar war
    uint32_t minFreeHeap = esp_get_minimum_free_heap_size();

    // Gesamter PSRAM-Speicher (wenn vorhanden)
    uint32_t totalPsram = heap_caps_get_total_size(MALLOC_CAP_SPIRAM);

    // Freier PSRAM-Speicher (wenn vorhanden)
    uint32_t freePsram = heap_caps_get_free_size(MALLOC_CAP_SPIRAM);

    // CPU-Auslastung (simuliert hier als Beispiel)
    // Die tatsächliche CPU-Auslastung erfordert eine komplexere Implementierung oder ein externes Tool
    uint32_t cpuUsage = (rand() % 100);  // Zufälliger Wert für Demonstrationszwecke

    // Informationen über die Task-Stacks
    TaskStatus_t *pxTaskStatusArray;
    volatile UBaseType_t uxArraySize, x;
    uint32_t ulTotalRunTime;

    // Anzahl der Tasks
    uxArraySize = uxTaskGetNumberOfTasks();

    // Speicherplatz für die Statusinformationen der Tasks allokieren
    pxTaskStatusArray = (TaskStatus_t *)pvPortMalloc(uxArraySize * sizeof(TaskStatus_t));

    if (pxTaskStatusArray != NULL) {
        // Task-Statusinformationen abrufen
        uxArraySize = uxTaskGetSystemState(pxTaskStatusArray, uxArraySize, &ulTotalRunTime);
        // Task-Informationen ausgeben
        logger::info("ESP32", "Task information:");
        for (x = 0; x < uxArraySize; x++) {
            logger::info("ESP32", String("Task: ") + String(pxTaskStatusArray[x].pcTaskName) + String(", Stack: ") + String(pxTaskStatusArray[x].usStackHighWaterMark) + String(", Runtime: ") + String(pxTaskStatusArray[x].ulRunTimeCounter));
        }

        // Speicher freigeben
        vPortFree(pxTaskStatusArray);
    }

    // Systeminformationen ausgeben
    logger::info("ESP32", String("Free heap: ") + String(freeHeap) + String(" bytes"));
    logger::info("ESP32", String("Minimum free heap since boot: ") + String(minFreeHeap) + String(" bytes"));
    if (totalPsram > 0) {
        logger::info("ESP32", String("Total PSRAM: ") + String(totalPsram) + String(" bytes"));
        logger::info("ESP32", String("Free PSRAM: ") + String(freePsram) + String(" bytes"));
    }
    logger::info("ESP32", String("CPU Usage (simulated): ") + String(cpuUsage) + String("%"));
*/

}




void print_freq_info() {
    rtc_cpu_freq_config_t freq_config;
    rtc_clk_cpu_freq_get_config(&freq_config);

    // Reporting the CPU clock source
    const char* clk_source_str;
    switch (freq_config.source) {
        case RTC_CPU_FREQ_SRC_PLL:
            clk_source_str = "PLL";
            break;
        case RTC_CPU_FREQ_SRC_APLL:
            clk_source_str = "APLL";
            break;
        case RTC_CPU_FREQ_SRC_XTAL:
            clk_source_str = "XTAL";
            break;
        default:
            clk_source_str = "Unknown";
            break;
    }

    // Output to logger
    logger::info("ESP32", "Chip Info:");
    logger::info("ESP32", String("    CPU Clock Source: ") + String(clk_source_str));
    logger::info("ESP32", String("    Source Clock Frequency: ") + String(freq_config.source_freq_mhz) + String(" MHz"));
    logger::info("ESP32", String("    Divider: ") + String(freq_config.div));
    logger::info("ESP32", String("    Effective CPU Frequency: ") + String(freq_config.freq_mhz) + String(" MHz"));
}
const char *get_chip_model(esp_chip_model_t model)
{
    switch (model)
    {
    case CHIP_ESP32:
        return "ESP32";
    case CHIP_ESP32S2:
        return "ESP32-S2";
    case CHIP_ESP32S3:
        return "ESP32-S3";
    case CHIP_ESP32C3:
        return "ESP32-C3";
        //        case CHIP_ESP32C2:
        //            return "ESP32-C2";
        //        case CHIP_ESP32C6:
        //            return "ESP32-C6";
    case CHIP_ESP32H2:
        return "ESP32-H2";
        //        case CHIP_ESP32P4:
        //            return "ESP32-P4";
        //        case CHIP_POSIX_LINUX:
        //            return "POSIX/Linux Simulator";
    default:
        return "Unknown Model";
    }
}

void agv_esp32_print_system_info()
{
    // Chip-Informationen auslesen
    esp_chip_info_t chip_info;
    esp_chip_info(&chip_info);

    // Systeminformationen ausgeben
    logger::info("ESP32", "System information:");
    logger::info("ESP32", String("ESP32 Chip model: ") + String(get_chip_model(chip_info.model)));
    logger::info("ESP32", String("Number of CPU cores: ") + String(chip_info.cores));
    logger::info("ESP32", String("ESP32 Chip revision: ") + String(chip_info.revision));
    logger::info("ESP32", String("ESP-IDF version: ") + String(esp_get_idf_version()));

    // Features des Chips ausgeben
    logger::info("ESP32", "Chip features:");
    if (chip_info.features & CHIP_FEATURE_WIFI_BGN)
    {
        logger::info("ESP32", "  - 2.4GHz WiFi");
    }
    if (chip_info.features & CHIP_FEATURE_BLE)
    {
        logger::info("ESP32", "  - Bluetooth LE");
    }
    if (chip_info.features & CHIP_FEATURE_BT)
    {
        logger::info("ESP32", "  - Bluetooth Classic");
    }
    if (chip_info.features & CHIP_FEATURE_EMB_FLASH)
    {
        logger::info("ESP32", "  - Embedded Flash");
    }
    if (chip_info.features & CHIP_FEATURE_IEEE802154)
    {
        logger::info("ESP32", "  - IEEE 802.15.4");
    }
    if (chip_info.features & CHIP_FEATURE_EMB_PSRAM)
    {
        logger::info("ESP32", "  - has embedded psram");
    }


    // Taktfrequenz auslesen und ausgeben
    //Serial.printf("CPU frequency: %d MHz\n", getCpuFrequencyMhz() / 1000000);
    print_freq_info();

    // MAC-Adresse auslesen und ausgeben
    uint8_t mac[6];
    esp_read_mac(mac, ESP_MAC_WIFI_STA);
    logger::info("ESP32", String("MAC address: ") + String(mac[0], HEX) + ":" + String(mac[1], HEX) + ":" + String(mac[2], HEX) + ":" + String(mac[3], HEX) + ":" + String(mac[4], HEX) + ":" + String(mac[5], HEX));

    // Flash-Speicher auslesen und ausgeben
    logger::info("ESP32", String("Flash memory size: ") + String(spi_flash_get_chip_size() / (1024 * 1024)) + String(" MB"));
}
