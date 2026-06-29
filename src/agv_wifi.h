#ifndef __AGV_WIFI_H
	#define __AGV_WIFI_H

#include <Arduino.h>


/************************************************************
 *                  set wifi mode
*************************************************************/
//#define AGV_WIFI_MODE_DISABLED 0
//#define AGV_WIFI_MODE_AP 1
//#define AGV_WIFI_MODE_STATIC_IP 2
//#define AGV_WIFI_MODE_DHCP 3


//#define AGV_WIFI_MODE AGV_WIFI_MODE_DHCP

/************************************************************
 *            ap mode - settings  
*************************************************************/

//#define AGV_WIFI_AP_SSID "agv"
//#define AGV_WIFI_AP_PASSWD "0123456789"


/************************************************************
 *            static ip mode - settings  
*************************************************************/


//#define WLAN_SSID_CONFIG2

//#ifdef WLAN_SSID_CONFIG1
//    #define AGV_WIFI_NET_SSID "HTL Braunau - Schueler"
//     #define AGV_WIFI_NET_PASSWD "htlbraunau"
// #elif defined(WLAN_SSID_CONFIG2)
//    #define AGV_WIFI_NET_SSID "seminar.wlan"
//     #define AGV_WIFI_NET_PASSWD "Seminar!"
// #elif defined(WLAN_SSID_CONFIG3)
//    #define AGV_WIFI_NET_SSID "iPad B.RO."
//     #define AGV_WIFI_NET_PASSWD "supporttroppus"
// #elif defined(WLAN_SSID_CONFIG4)
//    #define AGV_WIFI_NET_SSID "dd-wrt"
//     #define AGV_WIFI_NET_PASSWD "supporttroppus"
// #elif defined(WLAN_SSID_CONFIG5)
//    #define AGV_WIFI_NET_SSID "HTL Braunau - Schueler"
//     #define AGV_WIFI_NET_PASSWD "htlbraunau"
// #endif 




/************************************************************
 *                      prototypes 
*************************************************************/


void agv_wifi_setWiFiMode(String newMode);
String agv_wifi_getCurrentWiFiMode();


void agv_wifi_setWifiModeData(String mode, String ssid, String passwd);
void agv_wifi_getWifiModeData(String &mode, String &ssid, String &passwd);


void init_wifi();
void task_wifiPageController(void *pvParameters);



#endif