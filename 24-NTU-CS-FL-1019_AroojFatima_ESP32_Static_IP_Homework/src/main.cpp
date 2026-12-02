#include <WiFi.h>
 
// WiFi credentials for Wokwi (public simulated network)
const char* ssid = "Wokwi-GUEST";
const char* password = "";
 
// Static IP Configuration (Wokwi subnet 10.13.37.x)
IPAddress local_IP(10, 13, 37, 200);
IPAddress gateway(10, 13, 37, 1);
IPAddress subnet(255, 255, 255, 0);
 
// DNS Addresses
IPAddress primaryDNS(8, 8, 8, 8);
IPAddress secondaryDNS(8, 8, 4, 4);
 
void setup() {
  Serial.begin(115200);
  delay(1000);
 
  Serial.println();
  Serial.println("ESP32 Static IP Homework");
  Serial.println("------------------------");
 
  // Set ESP32 to Station Mode
  WiFi.mode(WIFI_STA);
 
  // Configure Static IP before WiFi.begin()
  if (!WiFi.config(local_IP, gateway, subnet, primaryDNS, secondaryDNS)) {
    Serial.println("Static IP Configuration Failed!");
  } else {
   Serial.println("Static IP Configured Successfully!");
  }
 
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password, 6);   // channel 6 for Wokwi-GUEST
 
  // Wait up to 20 seconds
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 40) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  Serial.println();
 
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("WiFi Connected Successfully!");
    Serial.println("------------------------");
    Serial.println("Network Configuration");
    Serial.print("IP Address: ");    Serial.println(WiFi.localIP());
    Serial.print("Gateway: ");       Serial.println(WiFi.gatewayIP());
    Serial.print("Subnet Mask: ");   Serial.println(WiFi.subnetMask());
    Serial.print("Primary DNS: ");   Serial.println(WiFi.dnsIP(0));
    Serial.print("Secondary DNS: "); Serial.println(WiFi.dnsIP(1));
    Serial.println("------------------------");
  } else {
    Serial.println("WiFi Connection Failed!");
    Serial.print("WiFi Status Code: ");
    Serial.println(WiFi.status());
  }
}
 
void loop() {
  delay(1000);
}
