#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// ---- OLED SETUP ----
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

Adafruit_SSD1306 oled(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

// ---- PINS ----
#define LDR_Pin    6      // sensor input (active LOW)
#define ledPin     13     // LED output
#define BUTTONPIN  8      // reset button (to GND, use INPUT_PULLUP)
#define buzzer     5      // buzzer

// ---- STATE ----
int LDR_State      = HIGH;
int last_LDR_State = HIGH;
int button_state   = HIGH;  // with INPUT_PULLUP, unpressed = HIGH
int k              = 0;

// ---- HELPER: UPDATE OLED ----
void showCountOnOLED() {
  oled.clearDisplay();
  oled.setTextColor(SSD1306_WHITE);

  oled.setTextSize(2);
  oled.setCursor(0, 0);
  oled.println("COUNTER");

  oled.setTextSize(4);
  oled.setCursor(10, 24);
  oled.println(k);

  oled.display();
}

void setup() {
  pinMode(ledPin, OUTPUT);
  pinMode(buzzer, OUTPUT);

  // IMPORTANT: pull-up so pin is stable HIGH when nothing connected
  pinMode(LDR_Pin, INPUT_PULLUP);    
  pinMode(BUTTONPIN, INPUT_PULLUP);  // button between PIN 8 and GND

  Serial.begin(9600);

  // ---- OLED INIT ----
  if (!oled.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println("SSD1306 allocation failed");
    for (;;); // stop here if display fails
  }

  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.println("System Ready");
  oled.display();
  delay(1000);

  showCountOnOLED();
}

void loop() {
  LDR_State    = digitalRead(LDR_Pin);
  button_state = digitalRead(BUTTONPIN);

  // DEBUG (optional)
  // Serial.print("LDR=");
  // Serial.print(LDR_State);
  // Serial.print("  BTN=");
  // Serial.println(button_state);

  // ---- COUNT ON FALLING EDGE: HIGH -> LOW ----
  if (LDR_State == LOW && last_LDR_State == HIGH) {
    k++;
    showCountOnOLED();

    tone(buzzer, 1000);
    digitalWrite(ledPin, HIGH);
    delay(50);              // short beep
    noTone(buzzer);
    digitalWrite(ledPin, LOW);
  }

  // ---- RESET BUTTON (ACTIVE LOW) ----
  if (button_state == LOW) {   // button pressed
    k = 0;
    showCountOnOLED();
    delay(200);                // simple debounce
  }

  last_LDR_State = LDR_State;

  delay(10); // small delay to reduce noise
}
