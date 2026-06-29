#include <WiFi.h>
#include <HTTPClient.h>


#include "agv_config.h"
#include "agv_whereIsMyAGV.h"
#include "utils/agv_logging.h"
#include "agv_nvs.h"

//String baseUrl = "https://services01.htl-braunau.at/raspiSearch/raspi_update.php";


typedef struct
{
   bool enable;
   String group;
   String secret;
   String url;
}
AGV_WhereIsMyAGVSettings_t;


AGV_WhereIsMyAGVSettings_t agv_whereIsMyAGVSettings;


void __initalizeWhereIsMyAGVNamespaceValues()
{
    agv_nvs.initialSetBool("wima.enable", true);
    agv_nvs.initialSetString("wima.group", "agv");
    agv_nvs.initialSetString("wima.secret", "");
    agv_nvs.initialSetString("wima.url", "https://services01.htl-braunau.at/raspiSearch/raspi_update.php");
}

void __loadWhereIsMyAGVSettingsFromNVS()
{
    agv_whereIsMyAGVSettings.enable = agv_nvs.getBool("wima.enable", true);
    agv_whereIsMyAGVSettings.group = agv_nvs.getString("wima.group", "agv");
    agv_whereIsMyAGVSettings.secret = agv_nvs.getString("wima.secret", "");
    agv_whereIsMyAGVSettings.url = agv_nvs.getString("wima.url", "");
}

void agv_init_whereIsMyAGV()
{
    __initalizeWhereIsMyAGVNamespaceValues();
    __loadWhereIsMyAGVSettingsFromNVS();


}


void agv_whereIsMyAGV_updateGroup(String group)
{
    // mind 3 characters
    if (group.length() < 3)
        return;

    agv_whereIsMyAGVSettings.group = group;
    agv_nvs.setString("wima.group", group);
}

void agv_whereIsMyAGV_updateSecret(String secret)
{
    agv_whereIsMyAGVSettings.secret = secret;
    agv_nvs.setString("wima.secret", secret);
}

String agv_whereIsMyAGV_getGroup()
{
    return agv_whereIsMyAGVSettings.group;
}
String agv_whereIsMyAGV_getSecret()
{
    return agv_whereIsMyAGVSettings.secret;
}


void agv_whereIsMyAGV_enable()
{
    agv_whereIsMyAGVSettings.enable = true;
    agv_nvs.setBool("wima.enable", true);
}

void agv_whereIsMyAGV_disable()
{
    agv_whereIsMyAGVSettings.enable = false;
    agv_nvs.setBool("wima.enable", false);
}

bool agv_whereIsMyAGV_isEnabled()
{
    return agv_whereIsMyAGVSettings.enable;
}

void task_whereIsMyAGVNotifier(void *pvParameters)
{

    while (1)
    {
        if (WiFi.status() == WL_CONNECTED && agv_whereIsMyAGV_isEnabled())
        {
            HTTPClient http;

            String serverPath = agv_whereIsMyAGVSettings.url + "?mac="+WiFi.macAddress();
            serverPath = serverPath + "&ip="+WiFi.localIP().toString();
            serverPath = serverPath + "&updateIntervall=1";
            serverPath = serverPath + "&entryLifetime=3600";
            serverPath = serverPath + "&hostname="+agv_nvs.getString("hostname"); //+String(WiFi.getHostname());
            serverPath = serverPath + "&iface=wlan";
            serverPath = serverPath + "&group="+agv_whereIsMyAGVSettings.group;
            serverPath = serverPath + "&secretToken="+agv_whereIsMyAGVSettings.secret;


            // Your Domain name with URL path or IP address with path
            http.begin(serverPath.c_str());


            // Send HTTP GET request
            int httpResponseCode = http.GET();

            if (httpResponseCode > 0)
            {
                logger::info("WhereIsMyAGV", String("HTTP Response code: ") + String(httpResponseCode));
                String payload = http.getString();
                logger::info("WhereIsMyAGV", payload);
            }
            else
            {
                logger::error("WhereIsMyAGV", String("Error code: ") + String(httpResponseCode));
            }
            // Free resources
            http.end();
        }

    vTaskDelay(UPDATE_RATE_MS / portTICK_PERIOD_MS);


    }
}
