

#include <ESPAsyncWebServer.h>
#include "agv_web_restapi_utils.h"
#include "agv_config.h"
#include "agv_web_server.h"
#include "agv_nvs.h"

String JsonResponse::createErrorResponse(int httpStatusCode, const String &errorShortText, const String &errorLongText)
{
    JsonDocument errorDoc;
    errorDoc["code"] = httpStatusCode;
    errorDoc["status"] = "error";
    JsonObject errorDetails = errorDoc["details"].to<JsonObject>();

    errorDetails["shortDesc"] = errorShortText;
    errorDetails["longDesc"] = errorLongText;

    String response;
    serializeJson(errorDoc, response);
    return response;
}

String JsonResponse::createDataResponse(const JsonObject &data)
{
    JsonDocument jsonDoc;
    jsonDoc["code"] = 200;
    jsonDoc["status"] = "success";
    // JsonObject jsonData = jsonDoc.createNestedObject("data");
    JsonObject jsonData = jsonDoc["data"].to<JsonObject>();

    jsonData.set(data);

    String response;
    serializeJson(jsonDoc, response);
    return response;
}


bool api_hasRequiredKey(AsyncWebServerRequest* request, JsonVariant doc, const char* requiredKeys[], size_t keyCount)
{
    // Prüfen, ob JSON-Root überhaupt ein Objekt ist
    if (!doc.is<JsonObject>())
    {
        String errorResponse = JsonResponse::createErrorResponse(
            400,
            "Invalid JSON",
            "Expected a JSON object at the root."
        );
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return false;
    }

    // Alle erforderlichen Keys prüfen
    for (size_t i = 0; i < keyCount; i++)
    {
        const char* key = requiredKeys[i];
        if (doc[key].isNull())
        {
            String errorResponse = JsonResponse::createErrorResponse(
                400,
                "Missing Key",
                String("The '") + key + "' key is missing in the JSON payload."
            );
            request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
            return false;
        }
    }

    return true; // Alle Keys vorhanden
}


bool api_parseJsonBodyOrFail(
    AsyncWebServerRequest* request,
    const uint8_t* data, size_t len, size_t total,
    JsonDocument& doc  // <- außen bereitgestellt (RAM unter Kontrolle)
) {
    // Body als String zusammensetzen und säubern
    String body;
    body.reserve(total + 1);               // +1 für Null-Terminator
    body = String((const char*)data).substring(0, len);
    body.trim();

    // JSON deserialisieren
    DeserializationError err = deserializeJson(doc, body);
    if (err) {
        String errorResponse = JsonResponse::createErrorResponse(
            400, "Invalid JSON", "The provided JSON is invalid."
        );
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return false; // == null
    }

    // Sicherstellen, dass ein JSON-Objekt geliefert wurde (kein Array/Primitiv)
    if (!doc.is<JsonObject>()) {
        String errorResponse = JsonResponse::createErrorResponse(
            400, "Invalid JSON", "Expected a JSON object at the root."
        );
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return false; // == null
    }

    return true; // gültiges Objekt
}

bool api_content_no_json_type(AsyncWebServerRequest *request)
{

    // Überprüfe, ob der Content-Type "application/json" ist
    if (!request->hasHeader("Content-Type") || request->header("Content-Type") != "application/json")
    {
        request->send(400, "application/json", "{\"error\":\"Content-Type must be application/json\"}");
        return true;
    }
    return false;
}

bool api_content_length_zero(AsyncWebServerRequest *request)
{
    // Lese die JSON-Daten aus dem Request-Body
    if (request->contentLength() == 0)
    {
        request->send(400, "application/json", "{\"error\":\"Empty request body\"}");
        return true;
    }
    return false;
}

bool api_is_access_denied(AsyncWebServerRequest *request)
{
    if (agv_nvs.getBool("isApiProtected") == false)
        return false;

    if (!request->hasHeader("API-Key"))
    {
        String errorResponse = JsonResponse::createErrorResponse(HTTP_STATUS_UNAUTHORIZED_401, "Unauthorized", "missing API-Key in header.");

        request->send(HTTP_STATUS_UNAUTHORIZED_401, "application/json", errorResponse);
        return true;
    }

    String apiKey = request->getHeader("API-Key")->value();
    if (apiKey != agv_nvs.getString("apiKey"))
    {

        String errorResponse = JsonResponse::createErrorResponse(HTTP_STATUS_FORBIDDEN_403, "Forbitten", "access denied: wrong API-Key.");

        request->send(HTTP_STATUS_FORBIDDEN_403, "application/json", errorResponse);
        return true;
    }

    return false;
}
