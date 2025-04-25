#include <ESP8266WiFi.h>
#include <ESP8266WiFiMulti.h>
#include <Adafruit_MLX90640.h>

#include <WebSocketsClient_Generic.h>

#include <Hash.h>

ESP8266WiFiMulti WiFiMulti;
WebSocketsClient webSocket;
unsigned long lastFrameTime = 0;
const unsigned long frameInterval = 1000 / 32;  // ~62ms for 16Hz

#define WS_SERVER           "192.168.107.242"
#define WS_PORT             3001

bool alreadyConnected = false;
Adafruit_MLX90640 mlx;
float frame[32*24];

bool getFrameWithRetry() {
  for (int attempts = 0; attempts < 3; attempts++) {
    if (mlx.getFrame(frame) == 0) return true;
    delay(5);
  }
  return false;
}


void sendTXTMessage(){
  if (!getFrameWithRetry()) {
    Serial.println("Failed to get frame after retries");
  }else{
    Serial.println();
      String raw_json = "[";
      for (uint16_t i = 0; i < 768; i++) {
        raw_json += String(frame[i], 1);
        if (i < 767) raw_json += ",";
      }
      raw_json += "]";
    Serial.println(raw_json.length());
    webSocket.sendTXT(raw_json);
  }
}

void webSocketEvent(const WStype_t& type, uint8_t * payload, const size_t& length)
{
  switch (type)
  {
    case WStype_DISCONNECTED:
      if (alreadyConnected)
      {
        Serial.println("[WSc] Disconnected!");
        alreadyConnected = false;
      }

      break;

    case WStype_CONNECTED:
    {
      alreadyConnected = true;

      Serial.print("[WSc] Connected to url: ");
      Serial.println((char *) payload);

      // send message to server when Connected
      webSocket.sendTXT("Connected");
    }
    break;

    case WStype_TEXT:
      Serial.printf("[WSc] get text: %s\n", payload);
      break;

    case WStype_BIN:
      Serial.printf("[WSc] get binary length: %u\n", length);
      hexdump(payload, length);

      // send data to server
      webSocket.sendBIN(payload, length);
      break;

    case WStype_PING:
      // pong will be send automatically
      Serial.printf("[WSc] get ping\n");
      break;

    case WStype_PONG:
      // answer to a ping we send
      Serial.printf("[WSc] get pong\n");
      break;

    case WStype_ERROR:
    case WStype_FRAGMENT_TEXT_START:
    case WStype_FRAGMENT_BIN_START:
    case WStype_FRAGMENT:
    case WStype_FRAGMENT_FIN:
      break;

    default:
      break;
  }
}

const char* ssid     = "capstone"; // CHANGE HERE
const char* password = "safwan12"; // CHANGE HERE

void setup(){
  // Serial.begin(921600);
  Serial.begin(115200);
  Serial.print("\nStart ESP8266_WebSocketClient on ");

  WiFiMulti.addAP(ssid, password);

  while (WiFiMulti.run() != WL_CONNECTED){
    Serial.print("Connecting to (");
    Serial.print(ssid);
    Serial.print(", ");
    Serial.print(password);
    Serial.print(")");
    Serial.print("...");
    delay(100);
  }

  Serial.println();

  // Client address
  Serial.print("WebSockets Client started @ IP address: ");
  Serial.println(WiFi.localIP());

  // server address, port and URL
  Serial.print("Connecting to WebSockets Server @ ");
  Serial.println(WS_SERVER);


  webSocket.begin(WS_SERVER, WS_PORT, "/get_thermal");

  webSocket.onEvent(webSocketEvent);

  webSocket.setReconnectInterval(5000);

  webSocket.enableHeartbeat(15000, 3000, 2);

  Serial.print("Connected to WebSockets Server @ IP address: ");
  Serial.println(WS_SERVER);


    Serial.println("Adafruit MLX90640 Simple Test");
  if (! mlx.begin(MLX90640_I2CADDR_DEFAULT, &Wire)) {
    Serial.println("MLX90640 not found!");
    while (1) delay(10);
  }
  Wire.setClock(1000000);

  mlx.setMode(MLX90640_CHESS);
  mlx.setResolution(MLX90640_ADC_18BIT);
  mlx.setRefreshRate(MLX90640_16_HZ);
}
void loop() {
  webSocket.loop();

  unsigned long now = millis();
  if (now - lastFrameTime >= frameInterval) {
    sendTXTMessage();
    lastFrameTime = now;
  }
}
