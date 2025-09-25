#include <WiFi.h>
#include <WebServer.h>
#include <LittleFS.h>
#include <Ultrasonic.h>

const char* ssid = "moto g35 5G_8995";
const char* password = "moto12345";

WebServer server(80);

// Ultrasonic sensor pins
#define TRIG_PIN 5
#define ECHO_PIN 18

// Initialize ultrasonic sensor
Ultrasonic ultrasonic(TRIG_PIN, ECHO_PIN);

void setup() {
  Serial.begin(115200);

  // Initialize LittleFS
  if (!LittleFS.begin()) {
    Serial.println("An Error has occurred while mounting LittleFS");
    return;
  }
  
  // Connect to Wi-Fi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nWiFi connected.");
  Serial.print("IP address: ");
  Serial.println(WiFi.localIP());

  // Serve static files from LittleFS
  server.on("/", []() {
    File file = LittleFS.open("/index.html", "r");
    server.streamFile(file, "text/html");
    file.close();
  });

  // Handle API request for distance
  server.on("/distance", HTTP_GET, []() {
    float distanceCm = ultrasonic.read(CM);
    server.send(200, "text/plain", String(distanceCm));
  });

  // Start the server
  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();
}