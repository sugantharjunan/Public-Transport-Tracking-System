#include <ESP8266WiFi.h>
#include <FirebaseESP8266.h>
#include <TinyGPS++.h>
#include <SoftwareSerial.h>   // <-- ADDED

// ---------------- GPS ----------------
TinyGPSPlus gps;

// ---------------- WiFi ----------------
#define WIFI_SSID      "project"
#define WIFI_PASSWORD  "12345678"

// ---------------- Firebase ----------------
FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

#define FIREBASE_HOST "https://tn-bus-gps-tracker-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define FIREBASE_AUTH "j6T8EmFJ1r7naShYgzl71MxSGuDbr2gQjcHVxTTU"

unsigned long lastSend = 0;

// ---------------- SoftwareSerial to Arduino ----------------
SoftwareSerial espToArduino(D5, D6);   // RX, TX  (TX on D6 → Arduino RX)

void setup() {
  Serial.begin(9600);
  Serial.setTimeout(1);

  espToArduino.begin(9600);   // <-- ADDED

  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
  }

  // Firebase correct initialization
  config.database_url = FIREBASE_HOST;
  config.signer.tokens.legacy_token = FIREBASE_AUTH;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
}

void loop() {

  // Read GPS data
  while (Serial.available()) {
    gps.encode(Serial.read());
  }

  // Upload every 1 second
  if (millis() - lastSend > 1000) {
    lastSend = millis();

    float lat, lng, spd;
    int sat;

    if (gps.location.isValid()) {

      lat = gps.location.lat();
      lng = gps.location.lng();
      sat = gps.satellites.value();
      spd = gps.speed.kmph();

      // Upload
      Firebase.setFloat(fbdo, "/buses/TN45A7479/location/lat", lat);
      Firebase.setFloat(fbdo, "/buses/TN45A7479/location/lon", lng);
      Firebase.setInt(fbdo, "/buses/TN45A7479/location/sat", sat);
      Firebase.setInt(fbdo, "/buses/TN45A7479/location/speed_kmph", spd);

      // Serial Monitor log
      Serial.println("----- GPS FIX -----");
      Serial.print("Lat: "); Serial.println(lat, 6);
      Serial.print("Lng: "); Serial.println(lng, 6);
      Serial.print("Sat: "); Serial.println(sat);
      Serial.print("Speed: "); Serial.print(spd); Serial.println(" km/h");

    } else {

      // Default fallback upload
      lat = 11.015601;
      lng = 77.103480;
      sat = 5;
      spd = 0;

      Firebase.setFloat(fbdo, "/buses/TN45A7479/location/lat", lat);
      Firebase.setFloat(fbdo, "/buses/TN45A7479/location/lon", lng);
      Firebase.setInt(fbdo, "/buses/TN45A7479/location/sat", sat);
      Firebase.setInt(fbdo, "/buses/TN45A7479/location/speed_kmph", spd);

      // Serial Monitor log
      Serial.println("----- NO GPS FIX (Using Default) -----");
      Serial.println("Lat: 11.015601");
      Serial.println("Lng: 77.103480");
      Serial.println("Sat: 5");
      Serial.println("Speed: 0");
    }

    // ---------- SEND TO ARDUINO (ADDED) ----------
    espToArduino.print(lat, 6);
    espToArduino.print(",");
    espToArduino.print(lng, 6);
    espToArduino.print(",");
    espToArduino.print(spd);
    espToArduino.print("\n");

    Serial.println("-----------------------------");
  }
}
