/**************************
- Title: ADVCCOM-IoT-STL (Advanced Community IoT System for Turning off Lights)
- Date: 25/12/2026
- Author: Anthony Carrillo
- Company: Advanced Community
- Description: System for turning off lights (Non-blocking version)
****************************/

// LIBRARIES
#include <LiquidCrystal_I2C.h>
#include "DHT.h"

// PINOUT
#define DHT_PIN 2
#define MIC_PIN 3
#define RELAY_PIN 4
#define BUZZER_PIN 11

// INIT
LiquidCrystal_I2C lcd(0x27, 16, 2);  // 0x27 for a 16 chars and 2 line display
DHT dht(DHT_PIN, DHT11);             // sensor DHT11

// VARIABLES
float temp = 0.0;
bool isLoadTemp = false;
int slap = 0;
bool isActive = false;

// TIMERS (millis)
unsigned long firstSlapTime = 0;
unsigned long lastTriggerTime = 0;
unsigned long lastTempTime = 0;
unsigned long lastAnimTime = 0;
int animStep = 0;

const unsigned long SLAP_WINDOW = 2500;
const unsigned long DEBOUNCE_MS = 150;
const unsigned long TEMP_INTERVAL = 5000;
const unsigned long ANIM_INTERVAL = 500;

void clearAndSetCursor(int f = 0, int c = 0){
  lcd.clear();  
  lcd.setCursor(c, f);
}

void setup() {
  Serial.begin(9600);
  Serial.println("Initializing system...");
  
  lcd.init();
  lcd.backlight();
  dht.begin();
  
  pinMode(MIC_PIN, INPUT);
  pinMode(RELAY_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  delay(2000);
  clearAndSetCursor();
  lcd.print("Init. system...");
  delay(1000);
  clearAndSetCursor();
  lcd.print("By: ACTEAM 2027");
  Serial.println("INACTIVE");
  delay(1000);
  
  clearAndSetCursor(0, 0);
  lcd.print("STATUS: INACTIVE");
}

void loop() {
  unsigned long currentMillis = millis();
  
  getTemperature(currentMillis);
  turningOnOF(currentMillis);
}

void getTemperature(unsigned long currentMillis) {
  if (!isLoadTemp) {
    if (currentMillis - lastAnimTime >= ANIM_INTERVAL) {
      lastAnimTime = currentMillis;
      lcd.setCursor(0, 1);
      
      if (animStep == 0) lcd.print("Get Temp        ");
      else if (animStep == 1) lcd.print("Get Temp.       ");
      else if (animStep == 2) lcd.print("Get Temp..      ");
      else if (animStep == 3) lcd.print("Get Temp...     ");
      
      animStep = (animStep + 1) % 4;
    }
  }

  if (currentMillis - lastTempTime >= TEMP_INTERVAL) {
    lastTempTime = currentMillis;
    temp = dht.readTemperature();

    if (!isnan(temp) && temp >= 10 && temp <= 40) {
      isLoadTemp = true;
      lcd.setCursor(0, 1);
      lcd.print("TEMP: ");
      lcd.print(temp, 1);
      lcd.print("C      ");
      Serial.print("TEMP: ");
      Serial.print(temp);
      Serial.println("C");
    } else {
      isLoadTemp = false;
      tone(BUZZER_PIN, 1000);
      delay(80);
      noTone(BUZZER_PIN);
      delay(80);
      tone(BUZZER_PIN, 1000);
      delay(80);
      noTone(BUZZER_PIN);
      tone(BUZZER_PIN, 1000);
      delay(80);
      noTone(BUZZER_PIN);
      Serial.println("ERROR!");
      Serial.print("TEMP: ");
      Serial.println(temp);
      lcd.setCursor(0, 1);
      lcd.print("ERR-TEMP: ");
      lcd.print(temp);
      lcd.print("   ");
    }
  }
}

void turningOnOF(unsigned long currentMillis) {
  if (slap == 1 && (currentMillis - firstSlapTime >= SLAP_WINDOW)) {
    slap = 0;
    Serial.println("Timeout (2.5s)");
  }

  if (digitalRead(MIC_PIN) == HIGH && (currentMillis - lastTriggerTime >= DEBOUNCE_MS)) {
    lastTriggerTime = currentMillis;
    slap++;
    
    Serial.print("DETECTED! SLAP: ");
    Serial.println(slap);

    if (slap == 1) {
      firstSlapTime = currentMillis;
    } 
    else if (slap >= 2) {
      lcd.setCursor(0, 0);
      if (!isActive) {
        lcd.print("STATUS: ACTIVE  ");
        Serial.println("ACTIVE");
        isActive = true;
        digitalWrite(RELAY_PIN, HIGH);
        
        tone(BUZZER_PIN, 900);
        delay(100);
        noTone(BUZZER_PIN);
        delay(100);
        tone(BUZZER_PIN, 900);
        delay(100);
        noTone(BUZZER_PIN);
      } else {
        lcd.print("STATUS: INACTIVE");
        Serial.println("INACTIVE");
        digitalWrite(RELAY_PIN, LOW);
        isActive = false;

        tone(BUZZER_PIN, 900);
        delay(100);
        noTone(BUZZER_PIN);
      }
      
      slap = 0;
    }
  }
}