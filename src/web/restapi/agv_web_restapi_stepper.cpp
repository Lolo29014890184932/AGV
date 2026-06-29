
#include "../../agv_web_server.h"

#include "agv_web_restapi_buzzer.h"
#include "agv_web_restapi_utils.h"
#include "agv_config.h"

#include "agv_stepper.h"
#include "utils/agv_utils.h"

void __handleStepperSetVelocity_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperSetVelocitySingle_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperEnable_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperSetMaxVelocityPerc_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperSetMaxAccelerationPerc_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperSetMoveAbsolute_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperSetMoveRelative_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperResetPosition_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);
void __handleStepperAbortMotion_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total);

void __handleStepperIsMoving_JSONGet(AsyncWebServerRequest *request);
void __handleStepperMotionMode_JSONGet(AsyncWebServerRequest *request);

void __handleStepperGetCurrentVelocity_JSONGet(AsyncWebServerRequest *request);
void __handleStepperGetCurrentPosition_JSONGet(AsyncWebServerRequest *request);

void agv_web_add_routes_stepper()
{

    String entryPoint1 = String(restAPIRootUrl) + "/agv/stepper/setVelocity";
    server.on(entryPoint1.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetVelocity_JSONPost);

    String entryPoint2 = String(restAPIRootUrl) + "/agv/stepper/enable";
    server.on(entryPoint2.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperEnable_JSONPost);

    String entryPoint3 = String(restAPIRootUrl) + "/agv/stepper/isMoving";
    server.on(entryPoint3.c_str(), HTTP_GET,
              __handleStepperIsMoving_JSONGet);

    String entryPoint4 = String(restAPIRootUrl) + "/agv/stepper/motionMode";
    server.on(entryPoint4.c_str(), HTTP_GET,
              __handleStepperMotionMode_JSONGet);

    String entryPoint5 = String(restAPIRootUrl) + "/agv/stepper/abortMotion";
    server.on(entryPoint5.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperAbortMotion_JSONPost);

    String entryPoint6 = String(restAPIRootUrl) + "/agv/stepper/resetPosition";
    server.on(entryPoint6.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperResetPosition_JSONPost);

    String entryPoint7 = String(restAPIRootUrl) + "/agv/stepper/getCurrentVelocity";
    server.on(entryPoint7.c_str(), HTTP_GET,
              __handleStepperGetCurrentVelocity_JSONGet);

    String entryPoint8 = String(restAPIRootUrl) + "/agv/stepper/getCurrentPosition";
    server.on(entryPoint8.c_str(), HTTP_GET,
              __handleStepperGetCurrentPosition_JSONGet);

    String entryPoint9 = String(restAPIRootUrl) + "/agv/stepper/setVelocitySingle";
    server.on(entryPoint9.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetVelocitySingle_JSONPost);

    String entryPoint10 = String(restAPIRootUrl) + "/agv/stepper/setMaxVelocityPerc";
    server.on(entryPoint10.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetMaxVelocityPerc_JSONPost);

    String entryPoint11 = String(restAPIRootUrl) + "/agv/stepper/setMaxAccelerationPerc";
    server.on(entryPoint11.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetMaxAccelerationPerc_JSONPost);

    String entryPoint12 = String(restAPIRootUrl) + "/agv/stepper/setMoveAbsolute";
    server.on(entryPoint12.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetMoveAbsolute_JSONPost);

    String entryPoint13 = String(restAPIRootUrl) + "/agv/stepper/setMoveRelative";
    server.on(entryPoint13.c_str(), HTTP_POST, [](AsyncWebServerRequest *request) { /* empty callback */ }, NULL, __handleStepperSetMoveRelative_JSONPost);
}


void __handleStepperSetMoveRelative_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"leftDelta_steps", "rightDelta_steps"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["leftDelta_steps"].is<long>() || !doc["rightDelta_steps"].is<long>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'leftDelta_steps' and 'rightDelta_steps' keys must be of type long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    long leftDelta_steps = doc["leftDelta_steps"];
    long rightDelta_steps = doc["rightDelta_steps"];

    int status = agv_stepperMoveRelativeBoth(leftDelta_steps, rightDelta_steps);

    // Bewegung konnte nicht gestartet werden
    if (status != AGV_OK)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid State", "The stepper motors are currently busy and cannot start a new movement.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setMoveRelative");

    jsonRespDataObj["leftDelta_steps"] = leftDelta_steps;
    jsonRespDataObj["rightDelta_steps"] = rightDelta_steps;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
    return;
}

void __handleStepperSetMoveAbsolute_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"leftPos_steps", "rightPos_steps"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // check if is of type long
    if (!doc["leftPos_steps"].is<long>() || !doc["rightPos_steps"].is<long>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'leftPos_steps' and 'rightPos_steps' keys must be of type long.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    long leftPos_steps = doc["leftPos_steps"];
    long rightPos_steps = doc["rightPos_steps"];

    int status = agv_stepperMoveAbsBoth(leftPos_steps, rightPos_steps);

    // Bewegung konnte nicht gestartet werden
    if (status != AGV_OK)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid State", "The stepper motors are currently busy and cannot start a new movement.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setMoveAbsolute");

    jsonRespDataObj["leftPos_steps"] = leftPos_steps;
    jsonRespDataObj["rightPos_steps"] = rightPos_steps;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
    return;
}

void __handleStepperSetMaxAccelerationPerc_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"maxAcc_perc"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // maxAcc_perc must be of type double
    if (!doc["maxAcc_perc"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'maxAcc_perc' key must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    double maxAccPerc = doc["maxAcc_perc"].as<double>();
    // maxAccPerc must be in range 0.0 to 100.0
    if (maxAccPerc < 0.0 || maxAccPerc > 100.0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'maxAcc_perc' key must be in range 0.0 to 100.0.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int status = agv_stepperSetMaxAccelerationPerc(maxAccPerc);

    // maxAccPerc could not be set, if motor is still moving
    if (status != AGV_OK)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid State", "The max acceleration percentage could not be set. Make sure the stepper motors are not moving.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setMaxAccelerationPerc");

    jsonRespDataObj["maxAcc_perc"] = maxAccPerc;
    jsonRespDataObj["maxAcc_radPerSec2"] = agv_stepperGetMaxAcceleration_radPerSec2();

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
    return;
}

void __handleStepperSetMaxVelocityPerc_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"maxVel_perc"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // maxVel_perc must be of type double
    if (!doc["maxVel_perc"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'maxVel_perc' key must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }
    double maxVelPerc = doc["maxVel_perc"].as<double>();
    // maxVelPerc must be in range 0.0 to 100.0
    if (maxVelPerc < 0.0 || maxVelPerc > 100.0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'maxVel_perc' key must be in range 0.0 to 100.0.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    int status = agv_stepperSetMaxVelocityPerc(maxVelPerc);

    // maxVelPerc could not be set, if motor is still moving
    if (status != AGV_OK)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid State", "The max velocity percentage could not be set. Make sure the stepper motors are not moving.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setMaxVelocityPerc");

    jsonRespDataObj["maxVel_perc"] = maxVelPerc;
    jsonRespDataObj["maxVel_radPerSec"] = agv_stepperGetMaxVelocity_radPerSec();

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
    return;
}

void __handleStepperSetVelocitySingle_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"vel_perc", "stepper"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // key vel_perc value must be of type double
    if (!doc["vel_perc"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'vel_perc' key must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // key stepper value must be of type string
    if (!doc["stepper"].is<const char *>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'stepper' key must be of type string.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setVelocitySingle");

    // doc["stepper"] must be either "left" or "right"
    String stepperStr = String(doc["stepper"].as<const char *>());
    double velPerc = doc["vel_perc"].as<double>();

    // velPerc must be in range -100.0 to 100.0
    if (velPerc < -100.0 || velPerc > 100.0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'vel_perc' key must be in range -100.0 to 100.0.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    if (stepperStr == "left")
    {
        agv_stepperSetVelocitySinglePerc(STEPPER_L, velPerc);
    }
    else if (stepperStr == "right")
    {
        agv_stepperSetVelocitySinglePerc(STEPPER_R, velPerc);
    }
    else
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'stepper' key must be either 'left' or 'right'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    jsonRespDataObj["stepper"] = stepperStr;
    jsonRespDataObj["vel_perc"] = velPerc;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperGetCurrentPosition_JSONGet(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/getCurrentPosition");

    long leftPosition = agv_stepperGetCurrentPos(STEPPER_L);
    long rightPosition = agv_stepperGetCurrentPos(STEPPER_R);

    // wird hier long auch richtig in JSON konvertiert? Siehe ArduinoJson Doku
    jsonRespDataObj["leftPosition"] = leftPosition;
    jsonRespDataObj["rightPosition"] = rightPosition;
    jsonRespDataObj["unit"] = "steps";
    jsonRespDataObj["stepsPerRevolution"] = STEPPER_STEPS_PER_REV;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperGetCurrentVelocity_JSONGet(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/getCurrentVelocity");

    double leftVelocity = agv_stepperGetCurrentVelocity(STEPPER_L);
    double rightVelocity = agv_stepperGetCurrentVelocity(STEPPER_R);

    jsonRespDataObj["leftVelocity"] = leftVelocity;
    jsonRespDataObj["rightVelocity"] = rightVelocity;

    // Fehlerhaft: Berechnung liefert prozentwerte über 100%, was nicht sein kann!!!!
    // double leftVelocityPerc = (leftVelocity * 100.0) / STEPPER_MAX_VELOCITY_RAD_PER_SEC;
    // double rightVelocityPerc = (rightVelocity * 100.0) / STEPPER_MAX_VELOCITY_RAD_PER_SEC;
    // jsonRespDataObj["leftVelocityPerc"] = leftVelocityPerc;
    // jsonRespDataObj["rightVelocityPerc"] = rightVelocityPerc;
    jsonRespDataObj["unit"] = "radPerSec";
    jsonRespDataObj["maxVelocity"] = STEPPER_MAX_VELOCITY_RAD_PER_SEC;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperResetPosition_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/resetPosition");

    int status = agv_stepperResetPositions();
    if (status == AGV_ERROR)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Stepper Busy", "Cannot reset stepper positions while steppers are moving.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    jsonRespDataObj["positionReset"] = true;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperAbortMotion_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/abortMotion");

    agv_stepperAbortMotion();

    jsonRespDataObj["aborted"] = true;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperMotionMode_JSONGet(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/motionMode");

    MOTIONMODE motionMode = agv_stepperGetMotionMode();

    if (motionMode == MOTION_MODE_IDLE)
        jsonRespDataObj["motionMode"] = "idle";
    else if (motionMode == MOTION_MODE_VEL)
        jsonRespDataObj["motionMode"] = "velocity";
    else if (motionMode == MOTION_MODE_POS)
        jsonRespDataObj["motionMode"] = "position";
    else if (motionMode == MOTION_MODE_POS_PLANNING)
        jsonRespDataObj["motionMode"] = "position_planning";
    else
        // should not happen :-)
        jsonRespDataObj["motionMode"] = "mode_unknown";

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperIsMoving_JSONGet(AsyncWebServerRequest *request)
{
    if (api_is_access_denied(request))
        return;

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/isMoving");

    bool isMoving = agv_steppersAreMoving();

    jsonRespDataObj["isMoving"] = isMoving;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperEnable_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"stepper"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // key value must be of type string
    if (!doc["stepper"].is<String>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'stepper' key must be of type string.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/enable");

    // doc["stepper"] darf nur die werte on oder off enthalten
    String stepperMode = doc["stepper"].as<String>();
    if (stepperMode != "on" && stepperMode != "off")
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'stepper' key must be one of the following values: 'on', 'off'.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    if (stepperMode == "on")
        agv_stepperEnable(true);
    else if (stepperMode == "off")
        agv_stepperEnable(false);

    // Daten dem JSON-Dokument hinzufügen
    jsonRespDataObj["stepper"] = stepperMode;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}

void __handleStepperSetVelocity_JSONPost(AsyncWebServerRequest *request, uint8_t *data, size_t len, size_t index, size_t total)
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
    const char *requiredKeys[] = {"velLeft_perc", "velRight_perc"};
    size_t keyCount = sizeof(requiredKeys) / sizeof(requiredKeys[0]);

    if (!api_hasRequiredKey(request, doc, requiredKeys, keyCount))
        return; // Fehlender Key -> Fehlerantwort wurde gesendet

    // key value must be of type double
    if (!doc["velLeft_perc"].is<double>() || !doc["velRight_perc"].is<double>())
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'velLeft_perc' and 'velRight_perc' keys must be of type double.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    // Erstelle das JSON-Dokument
    JsonDocument jsonRespDoc;
    JsonObject jsonRespDataObj = jsonRespDoc["data"].to<JsonObject>();

    // JSON-Antwort senden
    Serial.println("RestApi url: /agv/stepper/setVelocity");

    double velLeftPerc = doc["velLeft_perc"].as<double>();

    double velRightPerc = doc["velRight_perc"].as<double>();

    // werte mussen im Bereich -100.0 bis 100.0 liegen
    if (velLeftPerc < -100.0 || velLeftPerc > 100.0 || velRightPerc < -100.0 || velRightPerc > 100.0)
    {
        String errorResponse = JsonResponse::createErrorResponse(400, "Invalid Value", "The 'velLeft_perc' and 'velRight_perc' values must be between -100.0 and 100.0.");
        request->send(HTTP_STATUS_BAD_REQUEST_400, "application/json", errorResponse);
        return;
    }

    agv_stepperSetVelocityBothPerc(velLeftPerc, velRightPerc);

    jsonRespDataObj["velLeft_perc"] = velLeftPerc;
    jsonRespDataObj["velRight_perc"] = velRightPerc;

    String jsonResponse = JsonResponse::createDataResponse(jsonRespDataObj);

    // Sende die JSON-Antwort
    request->send(200, "application/json", jsonResponse);
}