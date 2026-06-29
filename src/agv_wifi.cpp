
#include <Arduino.h>
#include <WiFi.h>

#include <esp_system.h> // Für esp_random()

#include "agv_wifi.h"
#include "agv_lcdPageMng.h"
#include "utils/agv_logging.h"
#include "agv_nvs.h"
#include "utils/agv_utils.h"
#include <ctime>
#include <cstdlib>

AGV_Status __wifi_init_AP_mode();
// void __wifi_init_staticIP();
AGV_Status __wifi_init_STA_mode();

String __getRandomAP_SSID();
String __getRandomAP_PW(int length);
int __randomAP_channel();

void __initWifiNamespaceValues();

void __displayWifiModeInfo(LCDPage *lcdPage, int &rowIdx);
void __displayWifi_AP_Infos(LCDPage *lcdPage, int &rowIdx);
void __displayWifi_STA_Infos(LCDPage *lcdPage, int &rowIdx);

// Statische IP-Konfiguration
IPAddress agv_wifi_local_IP(192, 168, 1, 33);
IPAddress agv_wifi_gateway(192, 168, 1, 254);
IPAddress agv_wifi_subnet(255, 255, 255, 0);
IPAddress agv_wifi_primaryDNS(8, 8, 8, 8);
IPAddress agv_wifi_secondaryDNS(8, 8, 4, 4);

void __displayWifiModeInfo(LCDPage *lcdPage, int &rowIdx)
{
    // Den aktuellen WiFi-Modus abfragen
    WiFiMode_t currentMode = WiFi.getMode();

    lcdPage->setText(rowIdx, 0, "WifiMode: ");

    // Modus ausgeben
    switch (currentMode)
    {
    case WIFI_MODE_NULL:
        lcdPage->setText(rowIdx, 11, "disabled");
        break;
    case WIFI_MODE_STA:
        lcdPage->setText(rowIdx, 11, "STA     ");
        break;
    case WIFI_MODE_AP:
        lcdPage->setText(rowIdx, 11, "AP      ");
        break;
    case WIFI_MODE_APSTA:
        lcdPage->setText(rowIdx, 11, "AP+STA  ");
        break;
    default:
        lcdPage->setText(rowIdx, 11, "unknown ");
        break;
    }
}

void __displayWifi_AP_Infos(LCDPage *lcdPage, int &rowIdx)
{
    lcdPage->setText(++rowIdx, 0, "SSID:");
    lcdPage->setText(++rowIdx, 2, agv_nvs.getString("wifi.ap.ssid").c_str());

    lcdPage->setText(++rowIdx, 0, "PASSWD:");
    lcdPage->setText(++rowIdx, 2, agv_nvs.getString("wifi.ap.pw").c_str());

    // Ip Inforamtion ausgeben
    lcdPage->setText(++rowIdx, 0, "IP:");
    lcdPage->setText(++rowIdx, 2, WiFi.softAPIP().toString().c_str());

    lcdPage->setText(++rowIdx, 0, "Gateway:");
    lcdPage->setText(++rowIdx, 2, "no internet");

    lcdPage->setText(++rowIdx, 0, "Mask:");
    lcdPage->setText(++rowIdx, 2, WiFi.softAPSubnetMask().toString().c_str());

    lcdPage->setText(++rowIdx, 0, "DNS1:");
    lcdPage->setText(++rowIdx, 2, "no internet");
}

void __displayWifi_STA_Infos(LCDPage *lcdPage, int &rowIdx)
{
    // Ip Inforamtion ausgeben
    lcdPage->setText(++rowIdx, 0, "SSID:");
    lcdPage->setText(++rowIdx, 2, WiFi.SSID().c_str());

    // Ip Inforamtion ausgeben
    lcdPage->setText(++rowIdx, 0, "IP:");
    lcdPage->setText(++rowIdx, 2, WiFi.localIP().toString().c_str());

    lcdPage->setText(++rowIdx, 0, "Gateway:");
    lcdPage->setText(++rowIdx, 2, WiFi.gatewayIP().toString().c_str());

    lcdPage->setText(++rowIdx, 0, "Mask:");
    lcdPage->setText(++rowIdx, 2, WiFi.subnetMask().toString().c_str());

    lcdPage->setText(++rowIdx, 0, "DNS1:");
    lcdPage->setText(++rowIdx, 2, WiFi.dnsIP(0).toString().c_str());
}

void task_wifiPageController(void *pvParameters)
{
    while (1)
    {
        int rowIdx = 0;
        LCDPage *lcdPage = agv_pageManager->getPage(LCDPageMng::AGV_LCD_Pages::NETWORK);

        if (lcdPage != nullptr)
        {
            rowIdx++;
            __displayWifiModeInfo(lcdPage, rowIdx);

            if (agv_nvs.getString("wifi.mode") == "ap")
            {
                __displayWifi_AP_Infos(lcdPage, rowIdx);
            }
            else
            {
                __displayWifi_STA_Infos(lcdPage, rowIdx);
            }
        }

        vTaskDelay(pdMS_TO_TICKS(1000));
    }
}

void __initWifiNamespaceValues()
{
    String value;

    agv_nvs.initialSetString("wifi.mode", "wifi-02");

    // AP-Settings
    value = __getRandomAP_SSID();
    agv_nvs.initialSetString("wifi.ap.ssid", value);

    value = __getRandomAP_PW(10);
    agv_nvs.initialSetString("wifi.ap.pw", value);

    agv_nvs.initialSetInt("wifi.ap.ch", __randomAP_channel());

    // Wifi-01 - Settings
    agv_nvs.initialSetString("wifi.1.ssid", "HTL-Braunau-IOT");
    agv_nvs.initialSetString("wifi.1.pw", "Braunau#5280");
    agv_nvs.initialSetBool("wifi.1.dhcp", true);
    // agv_nvs.initialSetString("wifi.1.ip", "0.0.0.0");
    // agv_nvs.initialSetString("wifi.1.mask", "255.255.255.0");
    // agv_nvs.initialSetString("wifi.1.gateway", "0.0.0.0");
    // agv_nvs.initialSetString("wifi.1.dns1", "8.8.8.8");
    // agv_nvs.initialSetString("wifi.1.dns2", "8.8.8.4");


    // Wifi-02 - Settings
    agv_nvs.initialSetString("wifi.2.ssid", "ssid2");
    agv_nvs.initialSetString("wifi.2.pw", "secret123");
    agv_nvs.initialSetBool("wifi.2.dhcp", true);
    // agv_nvs.initialSetString("wifi.2.ip", "0.0.0.0");
    // agv_nvs.initialSetString("wifi.2.mask", "255.255.255.0");
    // agv_nvs.initialSetString("wifi.2.gateway", "0.0.0.0");
    // agv_nvs.initialSetString("wifi.2.dns1", "8.8.8.8");
    // agv_nvs.initialSetString("wifi.2.dns2", "8.8.8.4");
}

void init_wifi()
{
    AGV_Status status;

    __initWifiNamespaceValues();

    bool wifiNotConnected = true;

    while (wifiNotConnected)
    {

        String wifiMode = agv_nvs.getString("wifi.mode");

        if (wifiMode == "ap")
        {
            status = __wifi_init_AP_mode();
            wifiNotConnected = false;
        }
        else if (wifiMode.startsWith("wifi-"))
        {
            status = __wifi_init_STA_mode();

            if (status == AGV_ERROR)
            {
                wifiNotConnected = true;
                Serial.println("Wifi: switching to AP-mode!!!!");
                agv_nvs.setString("wifi.mode", "ap");
            }
            else
            {
                wifiNotConnected = false;
            }
        }
        else
        {
            logger::error("WiFi", "ERROR: undefined wifi mode");
        }
    }
}

AGV_Status __wifi_init_AP_mode()
{
    String ssid = agv_nvs.getString("wifi.ap.ssid");
    String pw = agv_nvs.getString("wifi.ap.pw");

    int wifiChannel = agv_nvs.getInt("wifi.ap.ch");

    // WiFi in den Grundzustand versetzen
    WiFi.disconnect(true); // Trennt alle Verbindungen und vergisst gespeicherte Netzwerke
    WiFi.mode(WIFI_OFF);   // Schaltet das WiFi-Modul aus
    delay(100);            // Kurze Pause, um sicherzustellen, dass das Modul abgeschaltet ist

    // Starte den Access Point mit dem zufälligen Kanal
    WiFi.softAP(ssid, pw, wifiChannel);
    Serial.print("Wifi: AP Mode");

    IPAddress myIP = WiFi.softAPIP();

    Serial.print("ssid:");
    Serial.println(ssid);
    Serial.print("pw:");
    Serial.println(pw);
    Serial.print("IP:");
    Serial.println(myIP);

    return AGV_OK;
}

// void __wifi_init_staticIP()
// {
//     // Setze den WiFi-Modus auf STA (Station)
//     WiFi.mode(WIFI_STA);

//     // Konfiguriere die statische IP-Adresse
//     if (!WiFi.config(agv_wifi_local_IP,
//                      agv_wifi_gateway,
//                      agv_wifi_subnet,
//                      agv_wifi_primaryDNS,
//                      agv_wifi_secondaryDNS))
//     {
//         Serial.println("ERROR: Wifi Station konnte nicht konfiguriert werden");
//     }

//     // Verbinde mit dem WiFi-Netzwerk
//     WiFi.begin(AGV_WIFI_NET_SSID, AGV_WIFI_NET_PASSWD);

//     // Warte, bis die Verbindung hergestellt ist
//     while (WiFi.status() != WL_CONNECTED)
//     {
//         delay(1000);
//         Serial.println("Wifi: waiting for wifi connection ...");
//     }

//     // Verbindung hergestellt, IP-Adresse ausgeben
//     Serial.println("Wifi: connected ...");
//     Serial.print("Wifi: using ip-adress: ");
//     Serial.println(WiFi.localIP());
// }

// --- Hilfsfunktion: Statuscode lesbar ausgeben ---
const char *__wifi_status_to_string(wl_status_t status)
{
    switch (status)
    {
    case WL_IDLE_STATUS:
        return "Idle";
    case WL_NO_SSID_AVAIL:
        return "SSID not available";
    case WL_SCAN_COMPLETED:
        return "Scan completed";
    case WL_CONNECTED:
        return "Connected";
    case WL_CONNECT_FAILED:
        return "Connect failed";
    case WL_CONNECTION_LOST:
        return "Connection lost";
    case WL_DISCONNECTED:
        return "Disconnected";
    default:
        return "Unknown";
    }
}

AGV_Status __wifi_init_STA_mode()
{
    // --- NVS-Parameter lesen ---
    String wifiMode = agv_nvs.getString("wifi.mode");
    String ssid, pw;

    if (wifiMode == "wifi-01")
    {
        ssid = agv_nvs.getString("wifi.1.ssid");
        pw = agv_nvs.getString("wifi.1.pw");
    }
    else if (wifiMode == "wifi-02")
    {
        ssid = agv_nvs.getString("wifi.2.ssid");
        pw = agv_nvs.getString("wifi.2.pw");
    }
    else
    {
        logger::error("WiFi", "Error: __wifi_init_STA_mode, unknown wifi mode");
        return AGV_ERROR;
    }

    if (ssid.isEmpty())
    {
        logger::error("WiFi", "Error: SSID is empty");
        return AGV_ERROR;
    }

    Serial.print("ssid: ");
    Serial.println(ssid);
    Serial.print("pw: ");
    Serial.println(pw);

    // --- WLAN in Grundzustand versetzen ---
    WiFi.persistent(false);      // keine Daten im Flash speichern
    WiFi.disconnect(true, true); // trennt und vergisst alle gespeicherten Netze
    WiFi.mode(WIFI_OFF);         // WLAN-Hardware kurz ausschalten
    delay(100);

    // --- STA-Modus aktivieren ---
    WiFi.mode(WIFI_STA);
    WiFi.setSleep(false);
    WiFi.setHostname("esp32-agv");
    // Optional: Land/Region setzen (für Kanäle 12/13)
    // WiFi.setCountry("AT");

    // --- Verbindung starten ---
    WiFi.begin(ssid.c_str(), pw.c_str());

    unsigned long startAttemptTime = millis();
    wl_status_t st;

    // --- 30 Sekunden lang versuchen, alle 1 s prüfen ---
    while ((st = WiFi.status()) != WL_CONNECTED)
    {
        if (millis() - startAttemptTime > 30000)
        {
            Serial.printf("Timeout, WiFi.status(): %d (%s)\n", st, __wifi_status_to_string(st));
            Serial.println("STA-Mode: not connected");
            return AGV_ERROR;
        }

        Serial.printf("Wifi: waiting for connection ... status=%d (%s)\n",
                      st, __wifi_status_to_string(st));
        delay(1000);
    }

    // --- Erfolgreich verbunden ---
    Serial.println("STA-Mode: connected ...");
    Serial.print("IP: ");
    Serial.println(WiFi.localIP());
    Serial.print("GW: ");
    Serial.println(WiFi.gatewayIP());
    Serial.print("DNS: ");
    Serial.println(WiFi.dnsIP());

    return AGV_OK;
}

void agv_wifi_setWiFiMode(String newMode)
{
    if (newMode != "ap" && newMode != "wifi-01" && newMode != "wifi-02")
    {
        Serial.println("ERROR: agv_wifi_setWiFiMode: invalid mode");
        return;
    }

    // Setze den neuen Modus in NVS
    agv_nvs.setString("wifi.mode", newMode);
}

String agv_wifi_getCurrentWiFiMode()
{
    return agv_nvs.getString("wifi.mode");
}

void agv_wifi_setWifiModeData(String mode, String ssid, String passwd)
{
    if (mode == "ap")
    {
        agv_nvs.setString("wifi.ap.ssid", ssid);
        agv_nvs.setString("wifi.ap.pw", passwd);
    }
    else if (mode == "wifi-01")
    {
        agv_nvs.setString("wifi.1.ssid", ssid);
        agv_nvs.setString("wifi.1.pw", passwd);
    }
    else if (mode == "wifi-02")
    {
        agv_nvs.setString("wifi.2.ssid", ssid);
        agv_nvs.setString("wifi.2.pw", passwd);
    }
    else
    {
        Serial.println("ERROR: agv_wifi_setWifiModeData: invalid mode");
    }
}

void agv_wifi_getWifiModeData(String &mode, String &ssid, String &passwd)
{
    if (mode == "ap")
    {
        ssid = agv_nvs.getString("wifi.ap.ssid");
        passwd = agv_nvs.getString("wifi.ap.pw");
    }
    else if (mode == "wifi-01")
    {
        ssid = agv_nvs.getString("wifi.1.ssid");
        passwd = agv_nvs.getString("wifi.1.pw");
    }
    else if (mode == "wifi-02")
    {
        ssid = agv_nvs.getString("wifi.2.ssid");
        passwd = agv_nvs.getString("wifi.2.pw");
    }
    else
    {
        ssid = "ERROR:unknown";
        passwd = "ERROR:unknown";
    }
}

String __getRandomAP_SSID()
{
    const char *prefix = "agv_";
    const int totalLength = 10;
    const int randomPartLength = totalLength - strlen(prefix);

    const char *validChars = "0123456789abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ";
    const int numOfLetters = strlen(validChars);

    String ssid = prefix; // Start mit festem Präfix

    seedRandomGenerator();

    // Generiere den zufälligen Teil der SSID
    for (int i = 0; i < randomPartLength; i++)
    {
        ssid += validChars[rand() % numOfLetters];
    }

    return ssid;
}

String __getRandomAP_PW(int length)
{
    String password;

    // WLAN-Passwörter müssen mindestens 8 Zeichen lang sein, bzw. max 10 sind hier zurlässig.
    length = MIN(MAX(length, 8), 10);

    const char *validChars = "0123456789abcdefghijklmnopqrstuvwxyz";
    const int numOfChars = strlen(validChars);

    // Seed für den Zufallsgenerator setzen, basierend auf einer echten Hardware-Zufallszahl
    seedRandomGenerator();

    // Generiere das zufällige Passwort
    for (int i = 0; i < length; i++)
    {
        password += validChars[rand() % numOfChars];
    }

    return password;
}

int __randomAP_channel()
{
    // Definiere die Kanalgrenzen (typischerweise 1 bis 11 oder 1 bis 13)
    const int minChannel = 1;
    const int maxChannel = 11;

    // Seed für den Zufallsgenerator setzen, basierend auf einer echten Hardware-Zufallszahl
    seedRandomGenerator();

    // Generiere einen zufälligen Kanal zwischen minChannel und maxChannel
    return rand() % (maxChannel - minChannel + 1) + minChannel;
}