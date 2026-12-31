// Include required headers for radio control
#include "esp_wifi.h"
#include "esp_bt.h"

const int ledPins[] = {0, 1, 3};
const int touchPin  = 5;     // TTP223 on GPIO 5
const int mosfetPin = 6;     // IRLZ44N gate on GPIO 6

// 1 hour in milliseconds (60 min * 60 sec * 1000 ms)
const unsigned long AUTO_OFF_DELAY = 3600000UL; 

volatile bool touched    = false;
bool lightsOn            = false;
int brightness           = 0;
unsigned long turnOnTime = 0;

void IRAM_ATTR onTouch() {
  touched = true;
};


void turnOnLights() {
  
  // Fade LEDs up
  for (brightness = 0; brightness <= 255; brightness += 5) {
    for (int i = 0; i < 3; i++) ledcWrite(ledPins[i], brightness);
    delay(20);
  };
  // Turn on indicator
  digitalWrite(mosfetPin, HIGH);
  
  // Record timestamp when turned on
  turnOnTime = millis();
};


void turnOffLights() {
  // Fade LEDs down
  for (brightness = 255; brightness >= 0; brightness -= 5) {
    for (int i = 0; i < 3; i++) ledcWrite(ledPins[i], brightness);
    delay(20);
  };
  // Turn off battery indicator
  digitalWrite(mosfetPin, LOW);
  lightsOn = false;
};


void setup() {
  // ===== DISABLE WIFI AND BLUETOOTH =====
  esp_wifi_stop();
  esp_wifi_deinit();

  esp_bt_controller_disable();
  esp_bt_controller_deinit();
  // =======================================

  for (int i = 0; i < 3; i++) {
    ledcAttach(ledPins[i], 5000, 8);
  };
  pinMode(touchPin, INPUT);
  pinMode(mosfetPin, OUTPUT);
  digitalWrite(mosfetPin, LOW); // indicator off at boot

  attachInterrupt(digitalPinToInterrupt(touchPin), onTouch, RISING);
};


void loop() {
  // Handle touch input
  if (touched) {
    touched  = false;
    lightsOn = !lightsOn;

    if (lightsOn) { turnOnLights();  } 
    else          { turnOffLights(); };
    
    delay(300); // debounce
  };

  // Check for auto-shutoff timeout
  if (lightsOn && (millis() - turnOnTime >= AUTO_OFF_DELAY)) {
    turnOffLights();
  };
};