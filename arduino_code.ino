#include <SoftwareSerial.h>
#include <LiquidCrystal.h>

// SIM800L serial pins
SoftwareSerial mySerial(8, 9);  // RX=8, TX=9 (SIM800L)

String defaultLocation = "https://www.google.com/maps/?q=11.015601,77.103480";

String gpsLat = "";
String gpsLon = "";
String gpsSpeed = "";
bool gpsReceived = false;

String latestNumber = "";

LiquidCrystal lcd(2, 3, 4, 5, 6, 7);

void setup() {
  Serial.begin(9600);       // ESP8266 -> Arduino on pins 0 (RX)
  mySerial.begin(9600);     

  lcd.begin(16, 2);
  lcd.clear();
  lcd.print("System Starting..");
  delay(1200);

  mySerial.println("AT");
  delay(300);
  mySerial.println("AT+CMGF=1");
  delay(300);
  mySerial.println("AT+CLIP=1");
  delay(300);

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("GPS Ready");
  lcd.setCursor(0, 1);
  lcd.print("Waiting Call...");
}

void loop() {

  // -------- RECEIVE GPS FROM ESP8266 --------
  if (Serial.available()) {
    String gpsData = Serial.readStringUntil('\n');
    gpsData.trim();

    int c1 = gpsData.indexOf(',');
    int c2 = gpsData.indexOf(',', c1 + 1);

    if (c1 != -1 && c2 != -1) {
      gpsLat = gpsData.substring(0, c1);
      gpsLon = gpsData.substring(c1 + 1, c2);
      gpsSpeed = gpsData.substring(c2 + 1);

      gpsReceived = true;

      // ---- LCD UPDATE ----
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Lat:");
      lcd.print(gpsLat.substring(0, min(11, gpsLat.length())));

      lcd.setCursor(0, 1);
      lcd.print("Lon:");
      lcd.print(gpsLon.substring(0, min(10, gpsLon.length())));

      delay(1500);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Speed:");
      lcd.print(gpsSpeed);
      lcd.print("km");

      delay(1500);
      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("GPS Ready");
      lcd.setCursor(0, 1);
      lcd.print("Waiting Call...");
    }
  }

  // ---------------- RECEIVE GSM CALL ----------------
  if (mySerial.available()) {
    String response = mySerial.readString();

    Serial.print("GSM Received: ");  // ADDED
    Serial.println(response);        // ADDED

    if (response.indexOf("+CLIP:") != -1) {

      Serial.println("Incoming Call Detected");   // ADDED

      latestNumber = extractNumber(response);

      Serial.print("Caller Number: ");            // ADDED
      Serial.println(latestNumber);               // ADDED

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Incoming Call:");
      lcd.setCursor(0, 1);
      lcd.print(latestNumber.substring(0, 16));

      sendTrackingSMS(latestNumber);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("SMS Sent");
      lcd.setCursor(0, 1);
      lcd.print(latestNumber.substring(0, 16));
      delay(1500);

      lcd.clear();
      lcd.setCursor(0, 0);
      lcd.print("Waiting Call...");
    }
  }
}

// ------- Extract phone number -------
String extractNumber(String msg) {
  int startIndex = msg.indexOf("\"") + 1;
  int endIndex = msg.indexOf("\"", startIndex);
  if (startIndex > 0 && endIndex > startIndex)
    return msg.substring(startIndex, endIndex);
  else
    return "+0000000000";
}

// ------- SEND SMS with GPS OR DEFAULT LOCATION -------
void sendTrackingSMS(String number) {

  Serial.println("Sending SMS..."); // ADDED

  String msg = "BUS TRACKING\n";
  msg += "Caller: " + number + "\n\n";

  if (gpsReceived) {
    msg += "TN45A7479\nEXP ERODE - COVAI\nBus_Tracking\n\n";
    msg += "Latitude: " + gpsLat + "\n";
    msg += "Longitude: " + gpsLon + "\n";
    msg += "Speed: " + gpsSpeed + " km/h\n\n";
    msg += "Google Map:\nhttps://www.google.com/maps/?q=" + gpsLat + "," + gpsLon;
  }
  else {
    msg += "TN45A7479\nEXP ERODE - COVAI\nBus_Tracking\n\n";
    msg += "Google Map:\n" + defaultLocation;
  }

  mySerial.println("AT+CMGF=1");
  delay(200);
  mySerial.print("AT+CMGS=\"");
  mySerial.print(number);
  mySerial.println("\"");
  delay(200);
  mySerial.println(msg);
  mySerial.write(26);
  delay(800);

  Serial.println("SMS Sent Successfully");  // ADDED
}
