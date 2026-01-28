#include <WiFi.h>
#include <HTTPClient.h>

#define MOISTUREPIN 34
#define RELAY_PIN 26
#define LED_PIN 25

#define MOISTURE_DRY 600      
#define MOISTURE_WET 400      
#define PUMP_DURATION 1000     

#define RELAY_ACTIVE_HIGH false

//wifi podaci

#define FIREBASE_URL "https://smart-plant-watering-sys-c1e6b-default-rtdb.firebaseio.com/plant.json"  

bool pumpOn = false;
unsigned long pumpStart = 0;
unsigned long lastRead = 0;
const unsigned long INTERVAL = 2000; 

void setup() {
  Serial.begin(115200);

  pinMode(RELAY_PIN, OUTPUT);
  pinMode(LED_PIN, OUTPUT);
  digitalWrite(LED_PIN, LOW);  

  if (RELAY_ACTIVE_HIGH) digitalWrite(RELAY_PIN, LOW);
  else digitalWrite(RELAY_PIN, HIGH);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  Serial.println("Pametno zalijevanje pokrenuto");


  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Povezivanje na WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println(" Povezano na WiFi!");
}

int readMoistureStable() {
  long sum = 0;
  const int samples = 50;
  for (int i = 0; i < samples; i++) {
    sum += analogRead(MOISTUREPIN);
    delay(2);
  }
  return sum / samples;
}

void loop() {
  unsigned long now = millis();

  if (now - lastRead >= INTERVAL) {
    lastRead = now;

    
    int soilMoisture = readMoistureStable();

    Serial.print("Vlaznost tla: ");
    Serial.println(soilMoisture);

    if (soilMoisture > MOISTURE_DRY && !pumpOn) {
      Serial.println("Tlo je SUHO – zalijevanje u toku");
      pumpOn = true;
      pumpStart = now;
      digitalWrite(LED_PIN, HIGH);   

      if (RELAY_ACTIVE_HIGH) digitalWrite(RELAY_PIN, HIGH); 
      else digitalWrite(RELAY_PIN, LOW);                     
    }
    else if (soilMoisture < MOISTURE_WET && pumpOn) {
      pumpOn = false;
      if (RELAY_ACTIVE_HIGH) digitalWrite(RELAY_PIN, LOW);
      else digitalWrite(RELAY_PIN, HIGH);                 
      Serial.println("Tlo je dovoljno vlažno – pumpa OFF");
    }

    if(WiFi.status() == WL_CONNECTED){
        HTTPClient http;
        http.begin(FIREBASE_URL);
        http.addHeader("Content-Type", "application/json");

        String json = "{";
        json += "\"soil\": " + String(soilMoisture) + ",";
        json += "\"pump\": " + String(pumpOn ? "true" : "false");
        json += "}";

        int httpResponseCode = http.PUT(json);
        if(httpResponseCode>0){
          Serial.println("Podaci poslani u Firebase");
        } else {
          Serial.println("GRESKA pri slanju podataka");
        }
        http.end();
    }

    Serial.println("----------------------------------");
  }

  if (pumpOn && millis() - pumpStart >= PUMP_DURATION) {
    pumpOn = false;
    if (RELAY_ACTIVE_HIGH) digitalWrite(RELAY_PIN, LOW); 
    else digitalWrite(RELAY_PIN, HIGH);                  
    Serial.println("Pumpa iskljucena nakon trajanja");
  }
}
