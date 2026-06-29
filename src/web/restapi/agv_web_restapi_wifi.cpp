

#include "../../agv_web_server.h"
#include "agv_web_restapi_utils.h"
#include "agv_web_restapi_pwm.h"
#include "utils/agv_utils.h"
#include "agv_pwm.h"
#include "agv_nvs.h"
#include "agv_wifi.h"

void __handle_WIFI_getSettings(AsyncWebServerRequest *request);
void __handle_WIFI_setActiveMode_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handle_WIFI_setModeData_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);


void agv_web_add_routes_wifi()
{
    String entryPoint1 = String(restAPIRootUrl) + "/agv/wifi/getWifiSettings";
    server.on(entryPoint1.c_str(), HTTP_GET, __handle_WIFI_getSettings);

    String entryPoint2 = String(restAPIRootUrl) + "/agv/wifi/setActiveMode";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handle_WIFI_setActiveMode_JSONPost);

    String entryPoint3 = String(restAPIRootUrl) + "/agv/wifi/setModeData";
    server.on(entryPoint3.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handle_WIFI_setModeData_JSONPost);
}

void __handle_WIFI_setModeData_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/wifi/setModeData");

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
    const char *requiredKeys[] = {"mode","ssid","passwd"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["mode"].is<String>() || !doc["ssid"].is<String>() || !doc["passwd"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'newMode' key must be of type String.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    String mode = doc["mode"].as<String>();
    String ssid = doc["ssid"].as<String>();
    String passwd = doc["passwd"].as<String>();


    // Überprüfe, ob der Wert von newMode einer der erlaubten Werte ist
    if (!(mode == "ap" || mode == "wifi-01" || mode == "wifi-02")) 
    {
        // kann nur die werte "ap", "wifi-01", "wifi-02" annehmen
        String errorResponse = JsonResponse::createErrorResponse(400, "Bad Request", "The key 'mode' can only have the values 'ap', 'wifi-01' or 'wifi-02'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    if(ssid.length()<=0  || ssid.length() >32)
    {
        // kann nur die werte "ap", "wifi-01", "wifi-02" annehmen
        String errorResponse = JsonResponse::createErrorResponse(400, "Bad Request", "The key 'ssid' must have a length between 1 and 32 characters.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    if(passwd.length()<8  || passwd.length() >63)
    {
        // kann nur die werte "ap", "wifi-01", "wifi-02" annehmen
        String errorResponse = JsonResponse::createErrorResponse(400, "Bad Request", "The key 'passwd' must have a length between 8 and 63 characters.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();


    agv_wifi_setWifiModeData(mode, ssid, passwd);

    agv_wifi_getWifiModeData(mode, ssid, passwd);

    jsonData["mode"] = mode;
    jsonData["ssid"] = ssid;
    jsonData["passwd"] = passwd;


    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_WIFI_setActiveMode_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/wifi/setActiveMode");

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
    const char *requiredKeys[] = {"newMode"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["newMode"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'newMode' key must be of type String.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    String newMode = doc["newMode"].as<String>();


    // Überprüfe, ob der Wert von newMode einer der erlaubten Werte ist
    if (!(newMode == "ap" || newMode == "wifi-01" || newMode == "wifi-02")) 
    {
        // kann nur die werte "ap", "wifi-01", "wifi-02" annehmen
        String errorResponse = JsonResponse::createErrorResponse(400, "Bad Request", "The key 'newMode' can only have the values 'ap', 'wifi-01' or 'wifi-02'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }


    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    agv_wifi_setWiFiMode(newMode);

    jsonData["newMode"] =  agv_wifi_getCurrentWiFiMode();


    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handle_WIFI_getSettings(AsyncWebServerRequest *request)
{

    if (api_is_access_denied(request))
    {
        return;
    }
    // Erstelle das JSON-Dokument
    JsonDocument jsonDoc;
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: c");

    jsonData["wifiMode"] = agv_nvs.getString("wifi.mode");

    JsonObject apSettings = jsonData["ap"].to<JsonObject>();
    apSettings["ssid"] = agv_nvs.getString("wifi.ap.ssid");
    apSettings["passwd"] = agv_nvs.getString("wifi.ap.pw");

    JsonObject wifi01Settings = jsonData["wifi_01"].to<JsonObject>();
    wifi01Settings["ssid"] = agv_nvs.getString("wifi.1.ssid");
    wifi01Settings["passwd"] = agv_nvs.getString("wifi.1.pw");

    JsonObject wifi02Settings = jsonData["wifi_02"].to<JsonObject>();
    wifi02Settings["ssid"] = agv_nvs.getString("wifi.2.ssid");
    wifi02Settings["passwd"] = agv_nvs.getString("wifi.2.pw");

    String jsonResponse = JsonResponse::createDataResponse(jsonData);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}
