/*
 * Arnab's AI-Enhanced Direction System - ESP32 Code
 * =================================================
 * 
 * This enhanced version adds MQTT and AI integration to your basic joystick system
 * Your existing hardware works perfectly - we just add cloud connectivity!
 * 
 * Hardware Connections (same as your current setup):
 * - Joystick VRx/VRy → A0 (shared pin)
 * - Joystick SW → D5
 * - LED Left → D1, Top → D2, Right → D3, Bottom → D4
 * 
 * New Features Added:
 * - WiFi connectivity
 * - MQTT communication with cloud AI
 * - Voice command processing via cloud
 * - Pattern learning integration
 * - Real-time dashboard updates
 */

#include <WiFi.h>
#include <PubSubClient.h>
#include <ArduinoJson.h>

// Pin assignments (SAME as your existing code)
const int joyPin = A0;  // Shared VRx/VRy on A0
const int swPin  = 5;   // Joystick switch (active LOW) - using GPIO5 directly
const int ledLeft   = 4; // GPIO4 (D1 equivalent)
const int ledTop    = 2; // GPIO2 (D2 equivalent) 
const int ledRight  = 0; // GPIO0 (D3 equivalent)
const int ledBottom = 15; // GPIO15 (D4 equivalent)

// Thresholds (SAME as your existing code)
const int CENTER = 512;
const int DEAD   = 200;

// NEW: WiFi and MQTT Configuration
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_PASSWORD";
const char* mqtt_server = "broker.hivemq.com";
const int mqtt_port = 1883;

// NEW: MQTT Topics for AI communication
const char* topic_joystick_out = "arnab/joystick/movement";
const char* topic_ai_command_in = "arnab/ai/processed_command";
const char* topic_voice_in = "arnab/voice/raw_command";
const char* topic_status = "arnab/system/status";

// NEW: Objects for connectivity
WiFiClient espClient;
PubSubClient mqttClient(espClient);

// NEW: State tracking
String lastDirection = "none";
String currentSource = "joystick";
unsigned long lastCommandTime = 0;
bool aiProcessingEnabled = true;

// SAME: LED control function
void allOff() {
  digitalWrite(ledLeft, LOW);
  digitalWrite(ledTop, LOW);
  digitalWrite(ledRight, LOW);
  digitalWrite(ledBottom, LOW);
}

// SAME: Basic setup (with WiFi added)
void setup() {
  Serial.begin(115200);
  Serial.println("🤖 Starting Arnab's AI-Enhanced Direction System");

  // SAME: Pin configuration
  pinMode(ledLeft, OUTPUT);
  pinMode(ledTop, OUTPUT);
  pinMode(ledRight, OUTPUT);
  pinMode(ledBottom, OUTPUT);
  pinMode(swPin, INPUT_PULLUP);

  allOff();
  
  // NEW: WiFi setup
  setupWiFi();
  
  // NEW: MQTT setup
  mqttClient.setServer(mqtt_server, mqtt_port);
  mqttClient.setCallback(mqttCallback);
  
  Serial.println("✅ System ready - Joystick + AI Cloud + Dashboard!");
}

// NEW: WiFi connection
void setupWiFi() {
  delay(10);
  Serial.print("🌐 Connecting to WiFi");
  WiFi.begin(ssid, password);
  
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  
  Serial.println("");
  Serial.println("✅ WiFi connected!");
  Serial.print("📡 IP address: ");
  Serial.println(WiFi.localIP());
}

// NEW: MQTT callback for AI commands
void mqttCallback(char* topic, byte* payload, unsigned int length) {
  String message = "";
  for (int i = 0; i < length; i++) {
    message += (char)payload[i];
  }
  
  Serial.print("📨 MQTT received [");
  Serial.print(topic);
  Serial.print("]: ");
  Serial.println(message);
  
  // Process AI-enhanced commands
  if (String(topic) == topic_ai_command_in) {
    processAICommand(message);
  }
  else if (String(topic) == topic_voice_in) {
    Serial.println("🎤 Voice command detected: " + message);
    currentSource = "voice";
    // Voice commands are processed by cloud AI, we'll receive result via topic_ai_command_in
  }
}

// NEW: Process AI-enhanced commands from cloud
void processAICommand(String jsonMessage) {
  StaticJsonDocument<512> doc;
  deserializeJson(doc, jsonMessage);
  
  // Extract AI-processed command
  JsonObject cmd = doc["processed_command"];
  String direction = cmd["direction"].as<String>();
  String source = cmd["source"].as<String>();
  float confidence = cmd["confidence"].as<float>();
  bool smoothed = cmd["smoothed"].as<bool>();
  
  Serial.print("🧠 AI Command - Direction: ");
  Serial.print(direction);
  Serial.print(", Source: ");
  Serial.print(source);
  Serial.print(", Confidence: ");
  Serial.print(confidence);
  Serial.println(smoothed ? " (smoothed)" : "");
  
  // Execute the AI-processed direction
  executeDirection(direction, source, confidence);
  
  // Show predictions if available
  if (doc["predictions"]["predictions"].size() > 0) {
    String nextPredicted = doc["predictions"]["predictions"][0]["direction"];
    float probability = doc["predictions"]["predictions"][0]["probability"];
    
    Serial.print("🔮 AI Prediction: ");
    Serial.print(nextPredicted);
    Serial.print(" (");
    Serial.print(probability * 100);
    Serial.println("% likely)");
  }
}

// NEW: Execute direction with AI enhancements
void executeDirection(String direction, String source, float confidence) {
  allOff(); // Start with all LEDs off
  
  lastDirection = direction;
  currentSource = source;
  lastCommandTime = millis();
  
  // Execute based on direction (SAME logic as your original code)
  if (direction == "left") {
    digitalWrite(ledRight, HIGH);   // Left command → Right LED ON
    Serial.println("← Left command → Right LED ON");
  }
  else if (direction == "right") {
    digitalWrite(ledLeft, HIGH);    // Right command → Left LED ON  
    Serial.println("→ Right command → Left LED ON");
  }
  else if (direction == "forward" || direction == "up") {
    digitalWrite(ledTop, HIGH);     // Forward/Up → Top LED ON
    Serial.println("↑ Forward command → Top LED ON");
  }
  else if (direction == "backward" || direction == "down") {
    digitalWrite(ledBottom, HIGH);  // Backward/Down → Bottom LED ON
    Serial.println("↓ Backward command → Bottom LED ON");
  }
  else if (direction == "stop" || direction == "none") {
    allOff();
    Serial.println("⏹ Stop command → All LEDs OFF");
  }
  
  // Visual feedback based on confidence
  if (confidence < 0.5) {
    // Low confidence - blink LED
    blinkCurrentLED(3);
  }
}

// NEW: Blink LED for low-confidence commands
void blinkCurrentLED(int times) {
  for (int i = 0; i < times; i++) {
    delay(100);
    allOff();
    delay(100);
    // Re-execute the last direction
    executeDirection(lastDirection, currentSource, 1.0);
  }
}

// NEW: MQTT connection management
void reconnectMQTT() {
  while (!mqttClient.connected()) {
    Serial.print("🔄 Attempting MQTT connection...");
    
    String clientId = "ArrabESP32-" + String(random(0xffff), HEX);
    
    if (mqttClient.connect(clientId.c_str())) {
      Serial.println("connected!");
      
      // Subscribe to AI command topics
      mqttClient.subscribe(topic_ai_command_in);
      mqttClient.subscribe(topic_voice_in);
      
      // Announce connection
      publishStatus("ESP32 connected - Ready for Arnab's commands!");
      
    } else {
      Serial.print("failed, rc=");
      Serial.print(mqttClient.state());
      Serial.println(" retrying in 5 seconds");
      delay(5000);
    }
  }
}

// NEW: Publish system status
void publishStatus(String message) {
  StaticJsonDocument<256> doc;
  doc["device"] = "ESP32";
  doc["message"] = message;
  doc["timestamp"] = millis();
  doc["wifi_strength"] = WiFi.RSSI();
  doc["last_direction"] = lastDirection;
  
  String output;
  serializeJson(doc, output);
  
  mqttClient.publish(topic_status, output.c_str());
}

// ENHANCED: Main loop with AI integration
void loop() {
  // NEW: Maintain MQTT connection
  if (!mqttClient.connected()) {
    reconnectMQTT();
  }
  mqttClient.loop();
  
  // SAME: Read joystick (your original code)
  int swState = digitalRead(swPin);
  int value = analogRead(joyPin);
  
  // Check for joystick movement (SAME logic as your original)
  String detectedDirection = "none";
  
  if (value > (CENTER - DEAD) && value < (CENTER + DEAD)) {
    detectedDirection = "none";  // Neutral position
  } else {
    if (swState == HIGH) {
      // Switch NOT pressed → Left/Right control (VRx)
      if (value < (CENTER - DEAD)) {
        detectedDirection = "left";
      } else if (value > (CENTER + DEAD)) {
        detectedDirection = "right";
      }
    } else {
      // Switch pressed → Up/Down control (VRy)  
      if (value < (CENTER - DEAD)) {
        detectedDirection = "forward";  // Up pressed
      } else if (value > (CENTER + DEAD)) {
        detectedDirection = "backward"; // Down pressed
      }
    }
  }
  
  // NEW: Send joystick data to AI cloud (only if changed)
  if (detectedDirection != lastDirection) {
    if (detectedDirection != "none") {
      publishJoystickMovement(detectedDirection, value, swState);
      currentSource = "joystick";
    }
    
    // For immediate response (same as your original), also execute locally
    if (!aiProcessingEnabled) {
      executeDirection(detectedDirection, "joystick", 1.0);
    }
  }
  
  // NEW: Timeout check - turn off LEDs after no activity
  if (millis() - lastCommandTime > 2000 && lastDirection != "none") {
    allOff();
    lastDirection = "none";
    Serial.println("⏱ Timeout - LEDs OFF");
  }
  
  delay(50); // SAME: debounce delay
}

// NEW: Publish joystick movement to cloud AI
void publishJoystickMovement(String direction, int analogValue, int switchState) {
  StaticJsonDocument<256> doc;
  doc["direction"] = direction;
  doc["analog_value"] = analogValue;
  doc["switch_pressed"] = (switchState == LOW);
  doc["timestamp"] = millis();
  doc["source"] = "esp32_joystick";
  
  String output;
  serializeJson(doc, output);
  
  mqttClient.publish(topic_joystick_out, output.c_str());
  
  Serial.print("📤 Sent to AI: ");
  Serial.println(direction);
}
