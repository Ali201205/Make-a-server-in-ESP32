#include <WiFi.h>

const char* ssid = "Your_Network_Name";
const char* password = "Your_Password";

WiFiServer server(80);
int ledPin = 2;

void setup() {
  Serial.begin(115200);
  pinMode(ledPin, OUTPUT);
  WiFi.begin(ssid, password);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
  Serial.print("IP: ");
  Serial.println(WiFi.localIP());
  server.begin();
}

void loop() {
  WiFiClient client = server.available();
  if (!client) return;

  String request = client.readStringUntil('\r');
  client.flush();

  if (request.indexOf("/ON") != -1) digitalWrite(ledPin, HIGH);
  if (request.indexOf("/OFF") != -1) digitalWrite(ledPin, LOW);

  client.println("HTTP/1.1 200 OK");
  client.println("Content-type:text/html");
  client.println();
  client.println("<h1>LED Control</h1>");
  client.println("<a href=\"/ON\">TURN ON</a><br>");
  client.println("<a href=\"/OFF\">TURN OFF</a>");
  client.println();
}