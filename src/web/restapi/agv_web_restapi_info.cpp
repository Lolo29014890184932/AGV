

#include "../../agv_web_server.h"

#include "agv_web_restapi_info.h"
#include "agv_web_restapi_utils.h"
#include "agv_nvs.h"
#include "agv_version.h"
#include <string.h>
#include "agv_config.h"
#include "esp_partition.h"
#include <nvs_flash.h>
#include <nvs.h>


void __handle_infoAGVGetRequest(AsyncWebServerRequest *request);
void __handle_infoESP32ChipGetRequest(AsyncWebServerRequest *request);
void __handle_infoTasksGetRequest(AsyncWebServerRequest *request);
void __handle_infoESP32NetworkGetRequest(AsyncWebServerRequest *request);
void __handle_infoESP32Partitions_GetRequest(AsyncWebServerRequest *request);


String __getResetReason(uint8_t reason);

String __encodePartitionTypes(esp_partition_type_t type);
String __encodePartitionSubtype(esp_partition_subtype_t subtype);


void agv_web_add_routes_info()
{

    String entryPoint1 = String(restAPIRootUrl) + "/info/agv";
    server.on(entryPoint1.c_str(), HTTP_GET, __handle_infoAGVGetRequest);

    String entryPoint2 = String(restAPIRootUrl) + "/info/esp32/chip";
    server.on(entryPoint2.c_str(), HTTP_GET, __handle_infoESP32ChipGetRequest);

    String entryPoint3 = String(restAPIRootUrl) + "/info/esp32/tasks";
    server.on(entryPoint3.c_str(), HTTP_GET, __handle_infoTasksGetRequest);

    String entryPoint4 = String(restAPIRootUrl) + "/info/esp32/network";
    server.on(entryPoint4.c_str(), HTTP_GET, __handle_infoESP32NetworkGetRequest);

    String entryPoint5 = String(restAPIRootUrl) + "/info/esp32/partitions";
    server.on(entryPoint5.c_str(), HTTP_GET, __handle_infoESP32Partitions_GetRequest);

    
            
}



void __handle_infoESP32Partitions_GetRequest(AsyncWebServerRequest *request)
{

    if (api_is_access_denied(request))
    {
        return;
    }

    Serial.println("RestApi url: " + request->url());

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    JsonArray jsonPartitions = jsonData["partitions"].to<JsonArray>();

    esp_partition_iterator_t it = esp_partition_find(ESP_PARTITION_TYPE_ANY, ESP_PARTITION_SUBTYPE_ANY, NULL);
    while (it != NULL)
    {
        const esp_partition_t *partition = esp_partition_get(it);

        JsonObject item = jsonPartitions.add<JsonObject>();
        item["name"] = partition->label;
        item["type"] = __encodePartitionTypes(partition->type);
        item["subtype"] = __encodePartitionSubtype(partition->subtype);

        char address_begin[11]; // "0x" + 8 Zeichen + Null-Terminierung
        sprintf(address_begin, "0x%08x", partition->address);
        item["address_begin"] = address_begin;

        char address_end[11]; // "0x" + 8 Zeichen + Null-Terminierung
        sprintf(address_end, "0x%08x", partition->address + partition->size);
        item["address_end"] = address_end;

        item["size_bytes"] = partition->size;

        char size_hex_bytes[11]; // "0x" + 8 Zeichen + Null-Terminierung
        sprintf(size_hex_bytes, "0x%08x", partition->size);
        item["size_hex_bytes"] = size_hex_bytes;

        item["encrypted"] = partition->encrypted ? "yes" : "no";

        it = esp_partition_next(it);
    }
    esp_partition_iterator_release(it);

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_infoTasksGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    // JSON-Antwort senden
    Serial.println("RestApi url: /info/tasks");

    JsonDocument jsonDoc;

    JsonObject jsonMemory = jsonDoc["memory"].to<JsonObject>();

    // FreeRTOS-Task-Informationen
    TaskStatus_t *taskStatusArray;
    UBaseType_t taskCount = uxTaskGetNumberOfTasks();

    taskStatusArray = (TaskStatus_t *)pvPortMalloc(taskCount * sizeof(TaskStatus_t));

    if (taskStatusArray != NULL)
    {

        /*
           taskCount = uxTaskGetSystemState(taskStatusArray, taskCount, NULL);
           JsonArray tasks = jsonDoc["tasks"].to<JsonArray>();


           for (UBaseType_t i = 0; i < taskCount; i++) {
             JsonObject task = tasks.add<JsonObject>();
             task["name"] = taskStatusArray[i].pcTaskName;
             task["stack_high_water_mark"] = taskStatusArray[i].usStackHighWaterMark;
             task["priority"] = taskStatusArray[i].uxCurrentPriority;
             task["task_number"] = taskStatusArray[i].xTaskNumber;
             task["run_time_counter"] = taskStatusArray[i].ulRunTimeCounter;
           }
           */
    }

    // Reset-Informationen
    JsonObject jsonReset = jsonDoc["reset"].to<JsonObject>();
    jsonReset["reset_reason"] = esp_reset_reason();

    String jsonResponse;
    serializeJson(jsonDoc, jsonResponse);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_infoESP32ChipGetRequest(AsyncWebServerRequest *request)
{

    if (api_is_access_denied(request))
    {
        return;
    }

    Serial.println("RestApi url: " + request->url());

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    JsonObject jsonMemory = jsonData["memory"].to<JsonObject>();

    jsonMemory["free_heap_bytes"] = ESP.getFreeHeap();
    jsonMemory["min_free_heap_bytes"] = ESP.getMinFreeHeap();
    jsonMemory["max_alloc_heap_bytes"] = ESP.getMaxAllocHeap();
    jsonMemory["total_heap"] = ESP.getHeapSize();

    // CPU-Informationen
    JsonObject jsonCPU = jsonData["cpu"].to<JsonObject>();
    jsonCPU["frequency_mhz"] = getCpuFrequencyMhz();
    jsonCPU["core_count"] = ESP.getChipCores();

    // Flash-Speicher-Informationen
    JsonObject jsonFlash = jsonData["flash"].to<JsonObject>();
    jsonFlash["chip_size_bytes"] = ESP.getFlashChipSize();
    jsonFlash["chip_mode"] = ESP.getFlashChipMode();
    jsonFlash["chip_speed_hz"] = ESP.getFlashChipSpeed();

    // Chip-Informationen
    JsonObject jsonChip = jsonData["chip"].to<JsonObject>();
    jsonChip["revision"] = ESP.getChipRevision();
    jsonChip["model"] = ESP.getChipModel();
    jsonChip["sdk_version"] = ESP.getSdkVersion();
    jsonChip["chip_id"] = String((uint32_t)ESP.getEfuseMac(), HEX); // Alternative Darstellung der Chip-ID

    // Reset-Informationen
    JsonObject jsonReset = jsonData["reset"].to<JsonObject>();
    uint8_t resetReason = esp_reset_reason(); // Funktion aus ESP-IDF

    jsonReset["reason_id"] = resetReason;
    jsonReset["reason_desc"] = __getResetReason(resetReason); // Menschlich lesbarer Reset-Grund

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_infoESP32NetworkGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    Serial.println("RestApi url: " + request->url());

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // Netzwerk-Informationen
    JsonObject jsonNetwork = jsonData["network"].to<JsonObject>();
    jsonNetwork["mac_address"] = WiFi.macAddress();
    jsonNetwork["ip_address"] = WiFi.localIP().toString();
    jsonNetwork["subnet_mask"] = WiFi.subnetMask().toString();
    jsonNetwork["ip_gateway"] = WiFi.gatewayIP().toString();
    jsonNetwork["ip_dns"] = WiFi.dnsIP().toString();
    jsonNetwork["hostname"] = WiFi.getHostname();
    jsonNetwork["ipv6"] = WiFi.localIPv6().toString();

    JsonObject jsonWifi = jsonData["wifi"].to<JsonObject>();

    jsonWifi["rssi_dBm"] = WiFi.RSSI();
    jsonWifi["ssid"] = WiFi.SSID();
    jsonWifi["bssid"] = WiFi.BSSIDstr();
    jsonWifi["connection_status"] = WiFi.status();
    jsonWifi["wifi_mode"] = WiFi.getMode();
    jsonWifi["channel"] = WiFi.channel();

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_infoAGVGetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    Serial.println("RestApi url: " + request->url());

    // Berechne die Uptime
    unsigned long currentTime = millis();
    unsigned long uptime = currentTime;

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    jsonData["uptime_sec"] = (long)uptime / 1000.0;
    jsonData["agv_name"] = agv_nvs.getString("hostname");
    jsonData["agv_uniqueID"] = "unused--";

    JsonObject jsonFirmware = jsonData["firmware"].to<JsonObject>();
    jsonFirmware["compile_date"] = AGV_BUILD_DATE;
    jsonFirmware["compile_time"] = AGV_BUILD_TIME;
    jsonFirmware["compile_datetime"] = AGV_BUILD_TIMESTAMP;
    jsonFirmware["version"] = AGV_VERSION;

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

// Funktion zur Rückgabe des menschenlesbaren Reset-Grundes
String __getResetReason(uint8_t reason)
{
    switch (reason)
    {
    case 1:
        return "Power-on Reset";
    case 3:
        return "Software Reset";
    case 4:
        return "Hardware Watchdog Reset";
    case 5:
        return "Exception Reset";
    case 6:
        return "Software Watchdog Reset";
    case 7:
        return "Deep Sleep Reset";
    case 8:
        return "Brownout Reset";
    case 9:
        return "SD/MMC Card Boot Reset";
    case 10:
        return "RTC Watchdog Reset";
    case 11:
        return "Core 1 Reset";
    case 12:
        return "Unknown Reset";
    case 15:
        return "SDIO Reset";
    default:
        return "Not mapped";
    }
}

String __encodePartitionTypes(esp_partition_type_t type)
{
    switch (type)
    {
    case ESP_PARTITION_TYPE_APP:
        return "app";
    case ESP_PARTITION_TYPE_DATA:
        return "data";
    case ESP_PARTITION_TYPE_ANY:
        return "any";
    default:
        return "unknown";
    }
}

// Funktion zur Kodierung der Partition-Subtypen
String __encodePartitionSubtype(esp_partition_subtype_t subtype)
{
    switch (subtype)
    {
    case ESP_PARTITION_SUBTYPE_APP_OTA_0:
        return "ota_0";
    case ESP_PARTITION_SUBTYPE_APP_OTA_1:
        return "ota_1";
    case ESP_PARTITION_SUBTYPE_APP_OTA_2:
        return "ota_2";
    case ESP_PARTITION_SUBTYPE_APP_OTA_3:
        return "ota_3";
    case ESP_PARTITION_SUBTYPE_APP_TEST:
        return "test";
    case ESP_PARTITION_SUBTYPE_DATA_OTA:
        return "ota";
    case ESP_PARTITION_SUBTYPE_DATA_PHY:
        return "phy";
    case ESP_PARTITION_SUBTYPE_DATA_NVS:
        return "nvs";
    case ESP_PARTITION_SUBTYPE_DATA_COREDUMP:
        return "coredump";
    case ESP_PARTITION_SUBTYPE_DATA_NVS_KEYS:
        return "nvs_keys";
    case ESP_PARTITION_SUBTYPE_DATA_EFUSE_EM:
        return "efuse_em";
    case ESP_PARTITION_SUBTYPE_DATA_UNDEFINED:
        return "undefined";
    case ESP_PARTITION_SUBTYPE_DATA_ESPHTTPD:
        return "esphttpd";
    case ESP_PARTITION_SUBTYPE_DATA_FAT:
        return "fat";
    case ESP_PARTITION_SUBTYPE_DATA_SPIFFS:
        return "spiffs";

    case ESP_PARTITION_SUBTYPE_ANY:
        return "any";
    default:
        return "unknown";
    }
}