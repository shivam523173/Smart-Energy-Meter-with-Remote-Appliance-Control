#define BLYNK_TEMPLATE_ID "TMPL3u7JmMmoK"
#define BLYNK_TEMPLATE_NAME "IoT Energy Meter"
#define BLYNK_PRINT Serial

#include "EmonLib.h"  
#include <EEPROM.h>  
#include <WiFi.h>  
#include <BlynkSimpleEsp32.h>  
#include <Wire.h>  
#include <LiquidCrystal_PCF8574.h> 
#include <ArduinoOTA.h> 

// --- LCD Definitions (Dual Bus) ---
LiquidCrystal_PCF8574 lcd(0x27);   // Main Display (Data) on Pins 21 & 22
LiquidCrystal_PCF8574 lcd2(0x27);  // Second Display (Branding) on Pins 25 & 26

// --- Credentials ---
const char auth[] = "YOUR_BLYNK_AUTH_TOKEN";  
const char ssid[] = "YOUR_WIFI_SSID"; 
const char pass[] = "YOUR_WIFI_PASSWORD"; 

// --- Calibration ---
const float vCalibration = 42.5;
const float currCalibration = 1.80;

EnergyMonitor emon;  
BlynkTimer timer;  

float kWh = 0.0;  
float cost = 0.0;  
const float ratePerkWh = 6.5;
unsigned long lastMillis = millis();  

const int addrKWh = 0; 
const int addrCost = 10;
int displayPage = 0;  
int brandingStep = 0; 

const int resetButtonPin = 4;
const int relay1Pin = 32;       
const int relay2Pin = 27;       
const int buzzerPin = 19;       // Buzzer Pin

bool isRelay1ON = false;        
bool isRelay2ON = false;        

BLYNK_CONNECTED() {
  // Sync the latest relay states from the cloud when connected
  Blynk.syncVirtual(V6); 
  Blynk.syncVirtual(V7); 
}

void setupOTA() {
  ArduinoOTA.setHostname("IoT-Energy-Meter");
  ArduinoOTA.setPort(3232);
  ArduinoOTA.begin();
}

void saveToEEPROM() {
  EEPROM.put(addrKWh, kWh);
  EEPROM.put(addrCost, cost);
  EEPROM.commit();
}

// Handles Display 2 (Branding/Names)
void updateBrandingScreen() {
  lcd2.setCursor(0, 0);
  lcd2.print("IoT Energy Meter");

  lcd2.setCursor(0, 1);
  lcd2.print("                "); 
  lcd2.setCursor(0, 1);
  
  switch (brandingStep) {
    case 0: lcd2.print("By: Nitish"); break;
    case 1: lcd2.print("By: Shivam"); break;
    case 2: lcd2.print("By: Rajneesh"); break;
    case 3: 
      lcd2.print("WiFi: ");
      lcd2.print(WiFi.RSSI());
      lcd2.print(" dBm");
      break;
    case 4:
      lcd2.print(isRelay1ON ? "R1:ON " : "R1:OFF ");
      lcd2.print(isRelay2ON ? "R2:ON" : "R2:OFF");
      break;
  }

  brandingStep++;
  if (brandingStep > 4) brandingStep = 0; 
}

// Handles Display 1 (Main Data)
void readAndSend() {
  emon.calcVI(20, 2000); 
  float V = emon.Vrms;
  float I = emon.Irms;
  
  if (V < 100) V = 0; 
  
  if (!isRelay1ON && !isRelay2ON) {
    I = 0.0; 
  } else if (I < 0.1) {
    I = 0.0; 
  }
  
  float P = V * I; 
  
  unsigned long currentMillis = millis();
  kWh += (P * (currentMillis - lastMillis)) / 3600000000.0;
  lastMillis = currentMillis;
  
  cost = kWh * ratePerkWh;

  Blynk.virtualWrite(V0, V);
  Blynk.virtualWrite(V1, I);
  Blynk.virtualWrite(V2, P);
  Blynk.virtualWrite(V3, kWh);
  Blynk.virtualWrite(V4, cost);

  lcd.clear();
  if (displayPage == 0) {
    lcd.setCursor(0, 0); lcd.print("V: "); lcd.print(V, 1); lcd.print("V");
    lcd.setCursor(0, 1); lcd.print("I: "); lcd.print(I, 2); lcd.print("A");
  } else {
    lcd.setCursor(0, 0); lcd.print("P: "); lcd.print(P, 1); lcd.print("W");
    lcd.setCursor(0, 1); lcd.print("E: "); lcd.print(kWh, 3); lcd.print("kWh");
  }
}

// Buzzer Beep Function
void beepBuzzer() {
  digitalWrite(buzzerPin, HIGH); 
  delay(200);                    
  digitalWrite(buzzerPin, LOW);  
}

// Relay 1 Control (Triggered by App Buttons OR Automations)
BLYNK_WRITE(V6) {
  isRelay1ON = param.asInt(); 
  digitalWrite(relay1Pin, isRelay1ON ? LOW : HIGH);
  beepBuzzer();
}

// Relay 2 Control
BLYNK_WRITE(V7) {
  isRelay2ON = param.asInt(); 
  digitalWrite(relay2Pin, isRelay2ON ? LOW : HIGH);
  beepBuzzer();
}

void setup() {
  Serial.begin(115200);

  pinMode(relay1Pin, OUTPUT);
  digitalWrite(relay1Pin, HIGH); 
  pinMode(relay2Pin, OUTPUT);
  digitalWrite(relay2Pin, HIGH); 

  // Buzzer setup
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); 

  Wire.begin(21, 22);   
  Wire1.begin(25, 26);  

  lcd.begin(16, 2, Wire);  
  lcd.setBacklight(255); 
  lcd.print("System Starting");

  lcd2.begin(16, 2, Wire1);
  lcd2.setBacklight(255);
  lcd2.print("Initializing...");

  EEPROM.begin(32);  
  EEPROM.get(addrKWh, kWh);
  EEPROM.get(addrCost, cost);
  
  if (isnan(kWh) || kWh < 0.0) kWh = 0.0;
  if (isnan(cost) || cost < 0.0) cost = 0.0;

  pinMode(resetButtonPin, INPUT_PULLUP);  
  
  WiFi.begin(ssid, pass);  
  while (WiFi.status() != WL_CONNECTED) { delay(500); Serial.print("."); }
  
  Blynk.config(auth);
  Blynk.connect();
  
  setupOTA();

  emon.voltage(35, vCalibration, 1.7);  
  emon.current(34, currCalibration);  

  timer.setInterval(2000L, readAndSend);           
  timer.setInterval(4000L, [](){ displayPage = !displayPage; }); 
  timer.setInterval(60000L, saveToEEPROM);         
  timer.setInterval(3000L, updateBrandingScreen);  
  
  lcd.clear();
  lcd2.clear();
}

void loop() {
  Blynk.run();  
  timer.run();  
  ArduinoOTA.handle(); 
  
  if (digitalRead(resetButtonPin) == LOW) {
    kWh = 0.0; cost = 0.0;
    saveToEEPROM();
    
    lcd.clear(); lcd.print("Resetting...");
    lcd2.clear(); lcd2.print("Data Cleared!");
    
    delay(1000);
  }
}
