/*
ResQ - Kayla Hewan
First draft
*/

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <TinyGPSPlus.h>
#include <SoftwareSerial.h>
#include <Adafruit_NeoPixel.h>

const int  SOS_PIN      = D1;
const int  GPS_RX_PIN   = D2;  
const int  GPS_TX_PIN   = D3;
const char LORA_FREQ[]  = "915"; 
const int  OLED_WIDTH   = 128;
const int  OLED_HEIGHT  = 64;    
const uint8_t OLED_ADDR = 0x3C;

Adafruit_SSD1306 display(OLED_WIDTH, OLED_HEIGHT, &Wire, -1);
TinyGPSPlus gps;
SoftwareSerial gpsSerial(GPS_RX_PIN, GPS_TX_PIN);
Adafruit_NeoPixel rgbLed(1, RGB_BUILTIN, NEO_GRB + NEO_KHZ800);

void blinkLED(uint8_t r, uint8_t g, uint8_t b, int times) {
  for (int i = 0; i < times; i++) {
    rgbLed.setPixelColor(0, rgbLed.Color(r, g, b));
    rgbLed.show();
    delay(200);
    rgbLed.setPixelColor(0, 0);
    rgbLed.show();
    delay(200);
  }
}
void blinkGreen() { blinkLED(0, 80, 0, 3); }   
void blinkRed()   { blinkLED(80, 0, 0, 5); }   

bool loraReady = false;
String lastStatus = "Ready";
unsigned long lastScreenUpdate = 0;

bool sendAT(const String &cmd, const char *expect, unsigned long timeoutMs) {
  while (Serial1.available()) Serial1.read();   
  Serial.print(">> "); Serial.println(cmd);
  Serial1.print(cmd);
  Serial1.print("\r\n");

  String reply = "";
  unsigned long start = millis();
  while (millis() - start < timeoutMs) {
    while (Serial1.available()) {
      char c = Serial1.read();
      reply += c;
      Serial.write(c);                         
      if (reply.indexOf(expect) >= 0) return true;
    }
  }
  Serial.println("  (timeout / unexpected reply)");
  return false;
}

bool setupLoRa() {
  if (!sendAT("AT", "+AT: OK", 1000)) return false;
  if (!sendAT("AT+MODE=TEST", "+MODE: TEST", 1000)) return false;
  String rf = String("AT+TEST=RFCFG,") + LORA_FREQ + ",SF7,125,12,15,14,ON,OFF,OFF";
  if (!sendAT(rf, "+TEST: RFCFG", 1000)) return false;
  return true;
}

void sendSOS() {
  String msg;
  if (gps.location.isValid()) {
msg = "SOS," + String(gps.location.lat(), 2) + "," + String(gps.location.lng(), 2);
  } else {
    msg = "SOS,NOFIX";
  }

  showMessage("Sending SOS...");
  bool ok = loraReady &&
            sendAT("AT+TEST=TXLRSTR,\"" + msg + "\"", "+TEST: TX DONE", 5000);

  lastStatus = ok ? "SOS sent!" : "Send FAILED";
  Serial.println(ok ? "SOS sent: " + msg : "SOS send failed");
  if (ok) blinkGreen(); else blinkRed();
}

void showMessage(const String &line) {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);
  display.println(line);
  display.display();
}

void updateScreen() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  display.setCursor(0, 0);

  display.println("SOS BEACON");
  display.print("LoRa: ");
  display.println(loraReady ? "OK" : "ERROR");

  if (gps.location.isValid()) {
display.print("Lat: "); display.println(gps.location.lat(), 2);
display.print("Lon: "); display.println(gps.location.lng(), 2);
  } else {
    display.println("GPS: searching...");
    display.println("(go outside)");
  }
  display.print("Sats: ");
  display.println(gps.satellites.isValid() ? gps.satellites.value() : 0);

  display.println(lastStatus);
  display.display();
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);      
  gpsSerial.begin(9600);     
  pinMode(SOS_PIN, INPUT_PULLUP);

  pinMode(PIN_RGB_EN, OUTPUT);
  digitalWrite(PIN_RGB_EN, HIGH);
  rgbLed.begin();
  rgbLed.clear();
  rgbLed.show();

  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) {
    Serial.println("OLED not found - check wiring/address");
  }
  showMessage("Starting...");
  delay(1000);

  loraReady = setupLoRa();
  Serial.println(loraReady ? "LoRa ready" : "LoRa setup FAILED - check D6/D7 wiring");
  if (!loraReady) blinkRed();
}

void loop() {
  while (gpsSerial.available()) {
    gps.encode(gpsSerial.read());
  }

  if (digitalRead(SOS_PIN) == LOW) {
    delay(50);
    if (digitalRead(SOS_PIN) == LOW) {
      sendSOS();
      while (digitalRead(SOS_PIN) == LOW) {}  
    }
  }

  if (millis() - lastScreenUpdate > 1000) {
    lastScreenUpdate = millis();
    updateScreen();
  }
}