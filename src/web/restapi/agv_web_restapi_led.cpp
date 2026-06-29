

#include "../../agv_web_server.h"

#include "agv_web_restapi_buzzer.h"
#include "agv_web_restapi_utils.h"
#include "agv_led.h"

void __handleLedOff_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleLedOn_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleLedFlashOnce_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleLedFlashInfinite_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleLedFlashNTimes_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);


bool __mapLedColor(const String& colorStr, LedColor& outColor)
{
    if (colorStr.equalsIgnoreCase("red"))
    {
        outColor = LED_COLOR_RED;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("green"))
    {
        outColor = LED_COLOR_GREEN;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("blue"))
    {
        outColor = LED_COLOR_BLUE;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("yellow"))
    {
        outColor = LED_COLOR_YELLOW;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("magenta"))
    {
        outColor = LED_COLOR_MAGENTA;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("cyan"))
    {
        outColor = LED_COLOR_CYAN;
        return true;
    }
    else if (colorStr.equalsIgnoreCase("white"))
    {
        outColor = LED_COLOR_WHITE;
        return true;
    }
    else
    {
        return false; // Unknown color
    }
}


void  agv_web_add_routes_led()
{

    String entryPoint1 = String(restAPIRootUrl) + "/agv/led/off";
    server.on(entryPoint1.c_str(), HTTP_POST,
                    [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL,
                    __handleLedOff_JSONPost);

    String entryPoint2 = String(restAPIRootUrl) + "/agv/led/on";
    server.on(entryPoint2.c_str(), HTTP_POST,
                    [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL,
                     __handleLedOn_JSONPost);

    String entryPoint3 = String(restAPIRootUrl) + "/agv/led/flashOnce";
    server.on(entryPoint3.c_str(), HTTP_POST,
                    [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL,
                    __handleLedFlashOnce_JSONPost);

    String entryPoint4 = String(restAPIRootUrl) + "/agv/led/flashInfinite";
    server.on(entryPoint4.c_str(), HTTP_POST,
                    [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL,
                    __handleLedFlashInfinite_JSONPost);

    String entryPoint5 = String(restAPIRootUrl) + "/agv/led/flashNTimes";
    server.on(entryPoint5.c_str(), HTTP_POST,
                    [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL,
                    __handleLedFlashNTimes_JSONPost);

}


void __handleLedFlashNTimes_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    Serial.println("RestApi url: /agv/led/flashNTimes");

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
    const char *requiredKeys[] = {"flashFrequency_Hz","numOfFlashes","color"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["flashFrequency_Hz"].is<int>() || !doc["numOfFlashes"].is<int>() || !doc["color"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'flashFrequency_Hz' key must be of type int, 'numOfFlashes' must be of type int, and 'color' must be of type String.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int flashFrequency_Hz = doc["flashFrequency_Hz"].as<int>();
    int numOfFlashes = doc["numOfFlashes"].as<int>();
    String color = doc["color"].as<String>();

    // flashFrequency_Hz must be between LED_MIN_FREQUENCY and LED_MAX_FREQUENCY
    if (flashFrequency_Hz < LED_MIN_FREQUENCY || flashFrequency_Hz > LED_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'flashFrequency_Hz' value must be between "+String(LED_MIN_FREQUENCY)+" and "+String(LED_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // numOfFlashes must be a pos value
    if (numOfFlashes <= 0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'numOfFlashes' value must be a positive integer.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // color must be "red", "green", "blue", "yellow, "purple", "cyan", "white"
    LedColor ledColor;
    if (!__mapLedColor(color, ledColor))
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' value must be one of the following: 'red', 'green', 'blue', 'yellow', 'magenta', 'cyan', 'white'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }



    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    agv_ledFlashNTimes(ledColor, (float)flashFrequency_Hz, numOfFlashes);

    jsonRespDataObj["flashFrequency_Hz"] = flashFrequency_Hz;
    jsonRespDataObj["numOfFlashes"] = numOfFlashes;
    jsonRespDataObj["color"] = color;


    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleLedFlashInfinite_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    Serial.println("RestApi url: /agv/led/flashInfinite");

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
    const char *requiredKeys[] = {"color","flashFrequency_Hz"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["color"].is<String>() || !doc["flashFrequency_Hz"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' key must be of type String and 'flashFrequency_Hz' must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    String color = doc["color"].as<String>();
    double flashFrequency_Hz = doc["flashFrequency_Hz"].as<double>();

    // color must be "red", "green", "blue", "yellow, "purple", "cyan", "white"
    LedColor ledColor;
    if (!__mapLedColor(color, ledColor))
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' value must be one of the following: 'red', 'green', 'blue', 'yellow', 'magenta', 'cyan', 'white'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // flashFrequency_Hz must be positive
    if (flashFrequency_Hz < LED_MIN_FREQUENCY || flashFrequency_Hz > LED_MAX_FREQUENCY)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'flashFrequency_Hz' value must be between "+String(LED_MIN_FREQUENCY)+" and "+String(LED_MAX_FREQUENCY)+" Hz.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }


    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    agv_ledFlashInfinite(ledColor, (float)flashFrequency_Hz);

    jsonRespDataObj["color"] = color;
    jsonRespDataObj["flashFrequency_Hz"] = flashFrequency_Hz;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);

}


void __handleLedFlashOnce_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    Serial.println("RestApi url: /agv/led/flashOnce");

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
    const char *requiredKeys[] = {"color","duration_ms"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["color"].is<String>() || !doc["duration_ms"].is<long>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' key must be of type String and 'duration_ms' must be of type long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    String color = doc["color"].as<String>();
    long duration_ms = doc["duration_ms"].as<long>();

    // color must be "red", "green", "blue", "yellow, "purple", "cyan", "white"
    LedColor ledColor;
    if (!__mapLedColor(color, ledColor))
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' value must be one of the following: 'red', 'green', 'blue', 'yellow', 'magenta', 'cyan', 'white'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // duration_ms must be positive
    if (duration_ms <= 0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'duration_ms' value must be a positive long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden

    agv_ledFlashOnce(ledColor, (unsigned long)duration_ms);

    jsonRespDataObj["color"] = color;
    jsonRespDataObj["duration_ms"] = duration_ms;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleLedOn_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{

    Serial.println("RestApi url: /agv/led/on");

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
    const char *requiredKeys[] = {"color"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["color"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' key must be of type String.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    String color = doc["color"].as<String>();

    // color must be "red", "green", "blue", "yellow, "purple", "cyan", "white"
    LedColor ledColor;
    if (!__mapLedColor(color, ledColor))
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'color' value must be one of the following: 'red', 'green', 'blue', 'yellow', 'magenta', 'cyan', 'white'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }


    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden


    agv_ledOn(ledColor);

    jsonRespDataObj["ledColor"] = color;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}


void __handleLedOff_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total) {

    Serial.println("RestApi url: /agv/led/off");

    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden

    agv_ledOff();

    jsonRespDataObj["status"] = "off";

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

