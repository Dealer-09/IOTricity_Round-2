#define BLYNK_TEMPLATE_ID "TMPL3NA_lNMQS"
#define BLYNK_TEMPLATE_NAME "Traffic system"
#define BLYNK_AUTH_TOKEN "51c_ehMoYEY0myU3VvdGF_UrN7ZF4xHt"

#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

// WiFi credentials
char ssid[] = "OnePlus Nord CE4";      // replace with your WiFi SSID
char pass[] = "x623fct2";  // replace with your WiFi password

// --- Pin assignments ---
const int joyPin = A0;  // Shared VRx/VRy on A0
const int swPin  = D5;  // Joystick switch (active LOW)

const int ledLeft   = D1; // GPIO5
const int ledTop    = D2; // GPIO4
const int ledRight  = D3; // GPIO0
const int ledBottom = D4; // GPIO2

// --- Thresholds ---
const int CENTER = 512;   // midpoint of analogRead (0–1023)
const int DEAD   = 200;   // neutral zone width

// Store last state to avoid flicker
int lastState = -1;

void allOff() {
  digitalWrite(ledLeft, LOW);
  digitalWrite(ledTop, LOW);
  digitalWrite(ledRight, LOW);
  digitalWrite(ledBottom, LOW);

  Blynk.virtualWrite(V0, 0);
  Blynk.virtualWrite(V1, 0);
  Blynk.virtualWrite(V2, 0);
  Blynk.virtualWrite(V3, 0);
  Blynk.virtualWrite(V4, 0);
}

void setup() {
  Serial.begin(115200);

  pinMode(ledLeft, OUTPUT);
  pinMode(ledTop, OUTPUT);
  pinMode(ledRight, OUTPUT);
  pinMode(ledBottom, OUTPUT);
  pinMode(swPin, INPUT_PULLUP);  // SW active LOW

  allOff();

  // Connect to WiFi + Blynk
  Blynk.begin(BLYNK_AUTH_TOKEN, ssid, pass);
}

void loop() {
  Blynk.run();

  int swState = digitalRead(swPin); // HIGH = not pressed, LOW = pressed
  int value   = analogRead(joyPin);

  int currentState = 0; // 0 = neutral, 1=left, 2=top, 3=right, 4=bottom

  // Neutral check
  if (value > (CENTER - DEAD) && value < (CENTER + DEAD)) {
    currentState = 0;
  }
  else if (swState == HIGH) {
    // Switch NOT pressed → Left/Right control (VRx)
    if (value < (CENTER - DEAD)) {
      currentState = 3; // Left pressed → Right LED ON
    }
    else if (value > (CENTER + DEAD)) {
      currentState = 1; // Right pressed → Left LED ON
    }
  }
  else {
    // Switch pressed → Up/Down control (VRy)
    if (value < (CENTER - DEAD)) {
      currentState = 2; // Down pressed → Top LED ON
    }
    else if (value > (CENTER + DEAD)) {
      currentState = 4; // Up pressed → Bottom LED ON
    }
  }

  // Only update if state changed
  if (currentState != lastState) {
    allOff(); // turn everything OFF first

    switch (currentState) {
      case 0: // Neutral
        Blynk.virtualWrite(V4, 1);
        Serial.println("Neutral → All OFF");
        break;
      case 1: // Left LED ON
        digitalWrite(ledLeft, HIGH);
        Blynk.virtualWrite(V0, 1);
        Serial.println("Right pressed → Left LED ON");
        break;
      case 2: // Top LED ON
        digitalWrite(ledTop, HIGH);
        Blynk.virtualWrite(V1, 1);
        Serial.println("Down pressed → Top LED ON");
        break;
      case 3: // Right LED ON
        digitalWrite(ledRight, HIGH);
        Blynk.virtualWrite(V2, 1);
        Serial.println("Left pressed → Right LED ON");
        break;
      case 4: // Bottom LED ON
        digitalWrite(ledBottom, HIGH);
        Blynk.virtualWrite(V3, 1);
        Serial.println("Up pressed → Bottom LED ON");
        break;
    }

    lastState = currentState; // remember state
  }

  delay(50); // small debounce/settle delay
}
