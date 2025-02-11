/*
CREATE A "config.h" and modify the following appropriately. you can delete this file afterwards
Note: best to leave SERVER_PORT at 443 or 8080 for firewall reasons 
(so make sure the server or whatever device the ESP is connecting to is running its web socket server on port 443 or 8080)
*/
#ifndef CONFIG_H
    #define CONFIG_H
    #define WIFI_SSID "your_ssid"
    #define WIFI_PASSWORD "your_pssw"
    #define SERVER_IP "your_ip_to_connect_to"
    #define SERVER_PORT 443
    #
#endif