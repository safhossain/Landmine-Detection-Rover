/*
CREATE A "config.h" and modify the following appropriately. you can delete this file afterwards
Note: best to leave SERVER_PORT at 443 or 8080 for firewall reasons 
note: WS_SERVER + WS_PORT is for the websocket server sending data
note: HTTP_SERVER_URL is the url to send the data from esp to elsewhere
*/
#ifndef CONFIG_H
    #define CONFIG_H
    #define WIFI_SSID "your_ssid"
    #define WIFI_PASSWORD "your_pssw"
    #define WS_SERVER "your_ip_to_connect_to"
    #define WS_PORT 443
    #define HTTP_SERVER_URL "http://your_ip_to_connect_to:http_port/your_path"
#endif