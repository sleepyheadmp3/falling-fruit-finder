#include "TFT_eSPI.h"
#include <WiFi.h>
#include <HTTPClient.h>
#include <Arduino_JSON.h>
#include <TinyGPS++.h>
#include <ESP32Servo.h>

const char* ssid = "";
const char* password = "";

#define BUTTON_LEFT 0
#define BUTTON_RIGHT 35
#define PIN_SG90 27

#define PWM_FREQ_HZ   50 // PWM signal frequency required for sg90 servos
#define PULSE_MIN_US  500 
#define PULSE_MAX_US  2400
#define PERIOD_US     (1000000UL / PWM_FREQ_HZ)
#define GPS_BAUDRATE 9600

volatile bool leftButtonPressed = false;
volatile bool rightButtonPressed = false;
double lat;
double lng;
int curr = 0;
JSONVar responseJSON;

TFT_eSPI tft = TFT_eSPI();
// TinyGPSPlus gps;
HTTPClient http;
Servo servo;

void setup() {
  Serial.begin(115200);
  // Serial2.begin(GPS_BAUDRATE, SERIAL_8N1, 16, 17);

  ESP32PWM::allocateTimer(0);
  servo.setPeriodHertz(PWM_FREQ_HZ);
  servo.attach(PIN_SG90, PULSE_MIN_US, PULSE_MAX_US);

  tft.init();
  tft.setRotation(1);  // landscape mode
  tft.fillScreen(TFT_BLACK);

  pinMode(BUTTON_LEFT, INPUT_PULLUP);
  pinMode(BUTTON_RIGHT, INPUT);
  attachInterrupt(digitalPinToInterrupt(BUTTON_LEFT), pressedLeftButton, FALLING);
  attachInterrupt(digitalPinToInterrupt(BUTTON_RIGHT), pressedRightButton, FALLING);

  // connect to wifi
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(1000);
    Serial.println("Connecting to WiFi...");
  }

  Serial.println("Connected to WiFi network!");

  unsigned long startTime = millis();
  if (WiFi.status() == WL_CONNECTED) {
    /* while (millis() - startTime < 30000) {
        while (Serial2.available()) {
            gps.encode(Serial2.read());
        }

        if (gps.location.isValid() && gps.location.age() < 2000) {
            break;
        }
    }

    if (!gps.location.isValid()) {
      Serial.println("GPS location unavailable!");
    }
    
    // if (gps.encode(Serial2.read())) {
      // get gps location
      lat = gps.location.lat();
      lng = gps.location.lng(); 
      */

      lat = 40.810586;
      lng = -73.962157;
      Serial.printf("Latitude: %.6f\nLongitude: %.6f\n", lat, lng);

      // get location list from API
      String loc_url = "https://fallingfruit.org/api/0.3/locations";
      String bounds = "?bounds=" + String(lat - 0.005, 6) + "%2C" + String(lng - 0.005, 6) + "|" +
                      String(lat + 0.005, 6) + "%2C" + String(lng + 0.005, 6) + 
                      "&center=" + String(lat, 6) + "," + String(lng, 6);
      String loc_params = "&muni=true&invasive=false&limit=100&offset=0&photo=false&count=false";

      http.begin(loc_url + bounds + loc_params);
      http.addHeader("Accept", "application/json");
      http.addHeader("x-api-key", "AKDJGHSD");

      if (http.GET() == 200) {
        String response = http.getString();
        responseJSON = JSON.parse(response);
        Serial.println("API response:");
        Serial.println(response);

        if (JSON.typeof(responseJSON) == "undefined") {
          Serial.println("Parsing input failed!");
          return;
        }

        if (responseJSON.length() == 0) {
          tft.print("No fruit nearby!");
          return;
        }

        Serial.println(responseJSON);
        http.end();
        fetchEntry(curr);
      }
      else {
        http.end();
        Serial.println("GET failed!");
      }

    // }

    /* if (millis() > 5000 && gps.charsProcessed() < 10) {
      Serial.println(F("No GPS data received: check wiring"));
    } */

  }
  else {
    Serial.println("WiFi not connected");
  }
}


void fetchEntry(int index) {
  // parse singular chosen entry
  JSONVar entry = responseJSON[index];

  String id = String(entry["id"]);
  double entry_lng = (double)(entry["lng"]);
  double entry_lat = (double)(entry["lat"]);
  JSONVar type_ids = entry["type_ids"];
  
  double distance  = TinyGPSPlus::distanceBetween(lat, lng, entry_lat, entry_lng);
  double degrees = TinyGPSPlus::courseTo(lat, lng, entry_lat, entry_lng);
  int direction = (int)((degrees + 45.0) / 90.0) % 4;
  int angles[4] = {20, 0, 180, 50};
  String cardinals[4] = {"north", "east", "south", "west"};

  // get plant type info
  JSONVar types = JSON.parse("[]");
  String type_url = "https://fallingfruit.org/api/0.3/types/";
  
  for (int t = 0; t < type_ids.length(); t++) {
    http.begin(type_url + String((int)type_ids[t]));
    http.addHeader("Accept", "application/json");
    http.addHeader("x-api-key", "AKDJGHSD");

    if (http.GET() != 200) {
      http.end();
      continue;
    }

    String type_response = http.getString();
    JSONVar typeJSON = JSON.parse(type_response);
    types[t] = typeJSON;
    http.end();
  }

  // display each plant type
  tft.fillScreen(TFT_BLACK);
  tft.setCursor(0, 0);
  tft.setTextWrap(true, false);
  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  tft.println("you're near a ...");
  tft.println();
  
  for (int i = 0; i < types.length(); i++) {
    String name = String(types[i]["common_names"]["en"][0]);
    String scientific_name = String(types[i]["scientific_names"][0]);
    String notes = String(types[i]["notes"]);

    tft.setTextColor(TFT_MAGENTA);
    tft.setTextSize(1);
    tft.println(name + "!");
    tft.setTextSize(1);
    tft.setTextColor(TFT_GREEN);
    tft.println("(" + scientific_name + ")");
    tft.println(notes);
  }

  tft.setTextColor(TFT_ORANGE);
  tft.setTextSize(2);
  tft.println(String(distance) + "m " + cardinals[direction] + "^_^");

  // move servo motor according to direction
  servo.write(angles[direction]);
}


void pressedLeftButton() {
  leftButtonPressed = true;
}


void pressedRightButton() {
  rightButtonPressed = true;
}


void loop() {
  if (leftButtonPressed) {
    curr = (curr - 1 + responseJSON.length()) % responseJSON.length();
    fetchEntry(curr);
    delay(250);
    leftButtonPressed = false;
  }

  if (rightButtonPressed) {
    curr = (curr + 1 + responseJSON.length()) % responseJSON.length();
    fetchEntry(curr);
    delay(250);
    rightButtonPressed = false;
  }
}
