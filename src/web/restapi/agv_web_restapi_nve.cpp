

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

void __handle_infoESP32_nve_namespaces_GetRequest(AsyncWebServerRequest *request);

void __handle_infoESP32_nve_KeysAndValue_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
bool arrayContains(JsonArray &array, const char *value);

void agv_web_add_routes_nve()
{

    String entryPoint1 = String(restAPIRootUrl) + "/nve/namespaces";
    server.on(entryPoint1.c_str(), HTTP_GET, __handle_infoESP32_nve_namespaces_GetRequest);

    String entryPoint2 = String(restAPIRootUrl) + "/nve/listKeysAndValues";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handle_infoESP32_nve_KeysAndValue_JsonPost);
}

void __handle_infoESP32_nve_KeysAndValue_JsonPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    if (api_is_access_denied(request))
        return;
    else if (api_content_no_json_type(request))
        return;
    else if (api_content_length_zero(request))
        return;

    JsonDocument doc;
    if (!api_parseJsonBodyOrFail(request, data, len, total, doc))
        return; // Fehler wude schon gesendet; einfach aussteigen

    // proof list of keys
    const char *requiredKeys[] = {"namespace"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // namespace must be of type string
    if (!doc["namespace"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'namespace' key must be of type string.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Initialize the NVS flash (if not already initialized)
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        nvs_flash_erase(); // Erase if partition is full or has a new version
        err = nvs_flash_init();
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    String namespaceValue = doc["namespace"].as<String>();

    // namespaceValue darf nicht leer sein --> json error response
    if (namespaceValue.length() == 0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'namespace' key must not be empty.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    jsonData["namespace"] = namespaceValue;

    JsonArray keyValueItems = jsonData["items"].to<JsonArray>();

    // Open the specified namespace
    nvs_handle_t nvs_handle;
    err = nvs_open(namespaceValue.c_str(), NVS_READONLY, &nvs_handle);
    // wenn fehler, dann json response
    if (err != ESP_OK)
    {   
        String errorResponse = JsonResponse::createErrorResponse(500, "NVS Error", "Failed to open NVS namespace: " + namespaceValue);
        request->send(HTTP_STATUS_INTERNAL_SERVER_ERROR_500, "application/json", errorResponse);
        return;
    }

    // Iterate over all entries in the namespace
    nvs_iterator_t it = nvs_entry_find(NVS_DEFAULT_PART_NAME, namespaceValue.c_str(), NVS_TYPE_ANY);
    while (it != nullptr)
    {
        nvs_entry_info_t info;
        nvs_entry_info(it, &info);

        JsonObject item = keyValueItems.add<JsonObject>();
        item["key"] = info.key;
        item["typeId"] = info.type;

        // Retrieve value based on data type
        if (info.type == NVS_TYPE_U8)
        {
            uint8_t value;
            nvs_get_u8(nvs_handle, info.key, &value);
            item["typeName"] = "uint8";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_I8)
        {
            int8_t value;
            nvs_get_i8(nvs_handle, info.key, &value);
            item["typeName"] = "int8";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_U16)
        {
            uint16_t value;
            nvs_get_u16(nvs_handle, info.key, &value);
            item["typeName"] = "uint16";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_I16)
        {
            int16_t value;
            nvs_get_i16(nvs_handle, info.key, &value);
            item["typeName"] = "int16";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_U32)
        {
            uint32_t value;
            nvs_get_u32(nvs_handle, info.key, &value);
            item["typeName"] = "uint32";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_I32)
        {
            int32_t value;
            nvs_get_i32(nvs_handle, info.key, &value);
            item["typeName"] = "int32";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_U64)
        {
            uint64_t value;
            nvs_get_u64(nvs_handle, info.key, &value);
            item["typeName"] = "uint64";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_I64)
        {
            int64_t value;
            nvs_get_i64(nvs_handle, info.key, &value);
            item["typeName"] = "int64";
            item["value"] = value;
        }
        else if (info.type == NVS_TYPE_STR)
        {
            size_t required_size;
            nvs_get_str(nvs_handle, info.key, nullptr, &required_size);
            char *strValue = (char *)malloc(required_size);
            nvs_get_str(nvs_handle, info.key, strValue, &required_size);
            item["typeName"] = "string";
            item["value"] = strValue;
            free(strValue);
        }
        else if (info.type == NVS_TYPE_BLOB)
        {
            size_t required_size;
            nvs_get_blob(nvs_handle, info.key, nullptr, &required_size);
            uint8_t *blobValue = (uint8_t *)malloc(required_size);
            nvs_get_blob(nvs_handle, info.key, blobValue, &required_size);
            item["typeName"] = "blob";
            JsonArray blobArray = item["value"].to<JsonArray>();
            for (size_t i = 0; i < required_size; i++)
            {
                blobArray.add(blobValue[i]);
            }
            free(blobValue);
        }
        else
        {
            item["typeName"] = "unknown";
            item["value"] = nullptr;
        }

        // Move to the next entry
        it = nvs_entry_next(it);
    }

    // Clean up and close NVS handle
    nvs_close(nvs_handle);

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_infoESP32_nve_namespaces_GetRequest(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
    {
        return;
    }

    Serial.println("RestApi url: " + request->url());

    // Initialisiere das NVS
    esp_err_t err = nvs_flash_init();
    if (err == ESP_ERR_NVS_NO_FREE_PAGES || err == ESP_ERR_NVS_NEW_VERSION_FOUND)
    {
        ESP_ERROR_CHECK(nvs_flash_erase());
        err = nvs_flash_init();
    }
    ESP_ERROR_CHECK(err);

    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    JsonArray jsonNamespaces = jsonData["namespaces"].to<JsonArray>();

    // NVS-Iterator für alle Einträge finden
    nvs_iterator_t it = nvs_entry_find(NVS_DEFAULT_PART_NAME, NULL, NVS_TYPE_ANY);
    if (it == NULL)
    {
        Serial.println("No entries found in NVS");
        request->send(200, "application/json", "{\"message\": \"No entries found in NVS\"}");
        return;
    }

    // Durch alle NVS-Einträge iterieren und die Namespace-Namen sammeln
    while (it != NULL)
    {
        nvs_entry_info_t info;
        nvs_entry_info(it, &info);

        // Prüfe, ob der Namespace-Name bereits im Array ist
        if (!arrayContains(jsonNamespaces, info.namespace_name))
        {
            jsonNamespaces.add(info.namespace_name);
        }
        // Gehe zum nächsten Eintrag
        it = nvs_entry_next(it);
    }

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

bool arrayContains(JsonArray &array, const char *value)
{
    for (const char *item : array)
    {
        if (strcmp(item, value) == 0)
        {
            return true;
        }
    }
    return false;
}
