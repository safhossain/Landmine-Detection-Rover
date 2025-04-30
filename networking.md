**Node.js** can communicate with **Arduino** over the web by using various communication methods, depending on your use case. Commonly, this involves connecting Arduino to the internet and exchanging data with a Node.js server. Here's how this can be achieved:

---

### **1. Using Arduino with an IoT Module (Wi-Fi, Ethernet, etc.):**
Arduino can communicate directly over the web if equipped with a Wi-Fi or Ethernet shield (e.g., ESP8266, ESP32). In this setup:
- Arduino sends/receives HTTP requests to/from a Node.js server.
- Node.js serves as a backend API or message broker.

#### **Example Setup**:
- **Arduino**:
  - Use libraries like `WiFi.h` or `HTTPClient.h` (for ESP32/ESP8266) to send HTTP requests.
  - Example: Sending sensor data to Node.js as a POST request.
- **Node.js**:
  - Use frameworks like Express to handle requests.
  - Example: Save sensor data to a database or send commands to Arduino.

#### **Sample Node.js Server**:
```javascript
const express = require('express');
const app = express();

app.use(express.json());

app.post('/sensor-data', (req, res) => {
  console.log('Sensor Data Received:', req.body);
  res.status(200).send('Data Received');
});

app.listen(3000, () => console.log('Server running on http://localhost:3000'));
```

#### **Sample Arduino Code** (ESP32/ESP8266):
```cpp
#include <WiFi.h>
#include <HTTPClient.h>

const char* ssid = "Your_SSID";
const char* password = "Your_PASSWORD";
const char* serverUrl = "http://<server_ip>:3000/sensor-data";

void setup() {
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) delay(1000);
  Serial.begin(115200);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    HTTPClient http;
    http.begin(serverUrl);
    http.addHeader("Content-Type", "application/json");

    String jsonPayload = "{\"temperature\": 25, \"humidity\": 60}";
    int httpResponseCode = http.POST(jsonPayload);

    Serial.println("Response Code: " + String(httpResponseCode));
    http.end();
  }
  delay(10000);
}
```

---

### **2. Using WebSockets for Real-Time Communication:**
WebSockets allow real-time, bi-directional communication between Arduino and Node.js.

- **Node.js**: Use libraries like `ws` or `socket.io`.
- **Arduino**: Use a WebSocket library for ESP8266/ESP32.

#### **Example Setup**:
- **Node.js Server**:
  ```javascript
  const WebSocket = require('ws');
  const server = new WebSocket.Server({ port: 8080 });

  server.on('connection', socket => {
    console.log('Client connected');

    socket.on('message', message => {
      console.log('Received:', message);
      socket.send('Acknowledged: ' + message);
    });
  });

  console.log('WebSocket server running on ws://localhost:8080');
  ```

- **Arduino WebSocket Client**:
  ```cpp
  #include <WiFi.h>
  #include <WebSocketClient.h>

  const char* ssid = "Your_SSID";
  const char* password = "Your_PASSWORD";
  const char* host = "your_server_ip";
  const int port = 8080;

  WiFiClient client;
  WebSocketClient webSocketClient;

  void setup() {
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(1000);

    if (client.connect(host, port)) {
      webSocketClient.path = "/";
      webSocketClient.host = host;
      webSocketClient.connect(client);
    }
  }

  void loop() {
    if (webSocketClient.connected()) {
      webSocketClient.sendData("Hello from Arduino");
      String message = webSocketClient.getData();
      if (message.length() > 0) Serial.println("Received: " + message);
    }
    delay(5000);
  }
  ```

---

### **3. Using MQTT for Lightweight Communication:**
For lightweight IoT communication, **MQTT** (Message Queuing Telemetry Transport) is ideal.

- **Node.js**: Use `mqtt` package to create a broker or client.
- **Arduino**: Use an MQTT client library like `PubSubClient`.

#### **Example Setup**:
- **Node.js**:
  ```javascript
  const mqtt = require('mqtt');
  const client = mqtt.connect('mqtt://broker.hivemq.com');

  client.on('connect', () => {
    client.subscribe('arduino/data', () => console.log('Subscribed to topic'));
    client.publish('arduino/command', 'LED_ON');
  });

  client.on('message', (topic, message) => {
    console.log(`Received message: ${message.toString()} on topic ${topic}`);
  });
  ```

- **Arduino**:
  ```cpp
  #include <WiFi.h>
  #include <PubSubClient.h>

  const char* ssid = "Your_SSID";
  const char* password = "Your_PASSWORD";
  const char* mqttServer = "broker.hivemq.com";
  const int mqttPort = 1883;

  WiFiClient espClient;
  PubSubClient client(espClient);

  void callback(char* topic, byte* payload, unsigned int length) {
    String message = "";
    for (int i = 0; i < length; i++) message += (char)payload[i];
    Serial.println("Message received: " + message);
  }

  void setup() {
    Serial.begin(115200);
    WiFi.begin(ssid, password);
    while (WiFi.status() != WL_CONNECTED) delay(1000);

    client.setServer(mqttServer, mqttPort);
    client.setCallback(callback);
    client.connect("ESP32Client");
    client.subscribe("arduino/command");
  }

  void loop() {
    client.loop();
    client.publish("arduino/data", "Sensor Data from Arduino");
    delay(5000);
  }
  ```

---

Would you like help implementing any specific communication protocol?