/*
 * Servo Switch for HomeKit with enhanced debugging
 */

#include <Arduino.h>
#include <ESP8266WiFi.h>
#include <ESP8266mDNS.h>
#include <arduino_homekit_server.h>
#include <Servo.h>

// Servo control
Servo myServo;
#define SERVO_PIN 2
int servoPosition = 0;
bool isServoMoving = false;
unsigned long servoMoveTime = 0;
#define SERVO_MOVE_DURATION 1000

// WiFi credentials
const char *ssid = "your wifi name";
const char *password = "your password";

// Forward declaration
extern "C" homekit_server_config_t config;
extern "C" homekit_characteristic_t cha_switch_on;

void setup() {
  Serial.begin(115200);
  Serial.println("\n\nStarting Servo HomeKit Device...");
  
  // Initialize servo
  myServo.attach(SERVO_PIN);
  myServo.write(servoPosition);
  
  // Comment out after first use if needed
  // homekit_storage_reset();
  
  wifi_connect();
  my_homekit_setup();
  
  Serial.println("HomeKit setup complete. Ready for pairing.");
  Serial.println("Use code: 111-11-111");
}

void loop() {
  my_homekit_loop();
  
  if (isServoMoving && (millis() - servoMoveTime >= SERVO_MOVE_DURATION)) {
    myServo.write(servoPosition);
    isServoMoving = false;
    
    if (cha_switch_on.value.bool_value) {
      cha_switch_on.value.bool_value = false;
      homekit_characteristic_notify(&cha_switch_on, cha_switch_on.value);
      Serial.println("Servo movement complete. Switch reset.");
    }
  }
  
  delay(10);
}

//==============================
// HomeKit functions
//==============================

void cha_switch_on_setter(const homekit_value_t value) {
  bool on = value.bool_value;
  cha_switch_on.value.bool_value = on;
  Serial.printf("Switch: %s\n", on ? "ON" : "OFF");
  
  if (on) {
    myServo.write(90);
    isServoMoving = true;
    servoMoveTime = millis();
    Serial.println("Servo moving to 90 degrees");
  }
}

void my_homekit_setup() {
  cha_switch_on.setter = cha_switch_on_setter;
  
  // Additional setup info
  Serial.println("Setting up HomeKit server...");
  arduino_homekit_setup(&config);
}

void my_homekit_loop() {
  arduino_homekit_loop();
  static uint32_t last_print = 0;
  
  if (millis() - last_print > 5000) {
    last_print = millis();
    Serial.printf("Status: Heap=%d, Clients=%d\n",
        ESP.getFreeHeap(), arduino_homekit_connected_clients_count());
  }
}

// WiFi connection with better feedback
void wifi_connect() {
  Serial.printf("Connecting to %s", ssid);
  WiFi.persistent(false);
  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\nWiFi connected!");
    Serial.printf("IP address: %s\n", WiFi.localIP().toString().c_str());
  } else {
    Serial.println("\nWiFi connection failed!");
    ESP.restart();
  }
}