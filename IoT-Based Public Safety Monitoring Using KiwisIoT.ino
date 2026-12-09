#include <ESP8266WiFi.h>
#include <KiwisIoT.h>

// Wi-Fi Credentials
const char* ssid = "YOUR_WIFI_NAME";
const char* pass = "YOUR_WIFI_PASSWORD";

// KiwisIoT Topic ID
const char* topic = "YOUR_TOPIC_ID";

// HC-SR04 Pins
#define TRIG_PIN D5
#define ECHO_PIN D6

// LDR Analog Pin
#define LDR_PIN A0

// Output Pins
#define LED_PIN D1
#define BUZZER_PIN D7

// Obstacle Detection Distance
const float OBSTACLE_LIMIT = 100.0;

// LDR Threshold
// Adjust after checking actual analog readings.
const int LIGHT_THRESHOLD = 400;

// KiwisIoT Object
KiwisIoT kiwisiot(ssid, pass, topic);

// Timing
unsigned long previousMillis = 0;
const unsigned long interval = 5000;

// Read Ultrasonic Distance
float getDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration =
    pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1.0;
  }

  float distance = duration * 0.0343 / 2.0;

  return distance;
}

void setup() {
  Serial.begin(115200);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);

  digitalWrite(TRIG_PIN, LOW);
  digitalWrite(LED_PIN, LOW);
  digitalWrite(BUZZER_PIN, LOW);

  Serial.println();
  Serial.println("SMART CYCLING SAFETY DEVICE");

  kiwisiot.begin();

  Serial.println("System Started");
}

void loop() {
  kiwisiot.run();

  unsigned long currentMillis = millis();

  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Read Ultrasonic Distance
    float distance = getDistance();

    // Read LDR Value
    int lightValue = analogRead(LDR_PIN);

    // Determine Obstacle Status
    bool obstacleDetected =
      (distance > 0 && distance <= OBSTACLE_LIMIT);

    // Automatic Headlight Control
    // This example assumes higher ADC readings
    // indicate brighter surroundings.
    bool lowLight =
      (lightValue < LIGHT_THRESHOLD);

    digitalWrite(
      LED_PIN,
      lowLight ? HIGH : LOW
    );

    // Buzzer Alert
    digitalWrite(
      BUZZER_PIN,
      obstacleDetected ? HIGH : LOW
    );

    // Status Values
    int obstacleStatus =
      obstacleDetected ? 1 : 0;

    int headlightStatus =
      lowLight ? 1 : 0;

    Serial.println("--------------------------");

    if (distance >= 0) {
      Serial.print("Obstacle Distance: ");
      Serial.print(distance);
      Serial.println(" cm");
    } else {
      Serial.println("Distance: No Echo");
    }

    Serial.print("Light Intensity: ");
    Serial.println(lightValue);

    Serial.print("Obstacle Status: ");
    Serial.println(
      obstacleDetected ? "DETECTED" : "CLEAR"
    );

    Serial.print("Headlight Status: ");
    Serial.println(
      lowLight ? "ON" : "OFF"
    );

    Serial.print("Buzzer: ");
    Serial.println(
      obstacleDetected ? "ON" : "OFF"
    );

    // Send Data to KiwisIoT
    kiwisiot.send(
      "0",
      String(distance, 1)
    );

    kiwisiot.send(
      "1",
      String(lightValue)
    );

    kiwisiot.send(
      "2",
      String(obstacleStatus)
    );

    kiwisiot.send(
      "3",
      String(headlightStatus)
    );

    Serial.println("Data Sent to KiwisIoT");
    Serial.println("--------------------------");
  }
}