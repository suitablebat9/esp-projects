#include <Adafruit_NeoPixel.h>

// Pin where the WS2812B data line is connected
#define LED_PIN 17

// Number of LEDs (3x5 array = 15 LEDs)
#define NUM_LEDS 15

// GPIO Pins for different modes
#define WATERFALL_PIN 16
#define SLOW_BLINK_PIN 23
#define MEDIUM_BLINK_PIN 22
#define FAST_BLINK_PIN 21
#define STATIC_RED_PIN 2 

// LED Strip Object
Adafruit_NeoPixel strip = Adafruit_NeoPixel(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);

// Timing definitions for blink speeds (in milliseconds)
#define SLOW_BLINK_INTERVAL 1000
#define MEDIUM_BLINK_INTERVAL 500
#define FAST_BLINK_INTERVAL 250

// LED color definitions (Red in this case)
#define RED strip.Color(255, 0, 0)

// Global variables for timing
unsigned long previousMillis = 0;

void setup() {
  // Initialize LED strip
  strip.begin();
  strip.show();  // Initialize all pixels to 'off'

  // Set up mode selection pins
  pinMode(WATERFALL_PIN, INPUT_PULLUP);
  pinMode(SLOW_BLINK_PIN, INPUT_PULLUP);
  pinMode(MEDIUM_BLINK_PIN, INPUT_PULLUP);
  pinMode(FAST_BLINK_PIN, INPUT_PULLUP);
  pinMode(STATIC_RED_PIN, INPUT_PULLUP);  // Setup for static red pin
}

void loop() {
  // Check which mode pin is grounded and call the corresponding function
  if (digitalRead(WATERFALL_PIN) == LOW) {
    waterfallEffect();
  } else if (digitalRead(SLOW_BLINK_PIN) == LOW) {
    blinkEffect(SLOW_BLINK_INTERVAL);
  } else if (digitalRead(MEDIUM_BLINK_PIN) == LOW) {
    blinkEffect(MEDIUM_BLINK_INTERVAL);
  } else if (digitalRead(FAST_BLINK_PIN) == LOW) {
    blinkEffect(FAST_BLINK_INTERVAL);
  } else if (digitalRead(STATIC_RED_PIN) == LOW) {
    staticRedEffect();  // Activate static red mode when GPIO 2 is grounded
  }
}

// Waterfall Effect: Light up each row (3 LEDs), then turn them off in reverse
void waterfallEffect() {
  // Light up each row (3 LEDs per row)
  for (int row = 0; row < 5; row++) {
    lightRow(row, RED);
    delay(200);  // Delay between each row lighting up
  }

  // Turn off each row in reverse
  for (int row = 0; row < 5; row++) {
    lightRow(row, 0);  // '0' turns the LEDs off
    delay(200);
  }
}

// Helper function to light up a row of 3 LEDs (row numbers 0 to 4)
void lightRow(int row, uint32_t color) {
  int start = row * 3;
  for (int i = 0; i < 3; i++) {
    strip.setPixelColor(start + i, color);
  }
  strip.show();
}

// Blink Effect: Blink all LEDs at a given interval
void blinkEffect(unsigned long interval) {
  unsigned long currentMillis = millis();
  
  if (currentMillis - previousMillis >= interval) {
    previousMillis = currentMillis;

    // Toggle between turning all LEDs on and off
    if (strip.getPixelColor(0) == 0) {
      setAllLEDs(RED);  // Turn all LEDs red
    } else {
      setAllLEDs(0);    // Turn all LEDs off
    }
    strip.show();
  }
}

// Static Red Effect: Turn all LEDs on and keep them static red
void staticRedEffect() {
  setAllLEDs(RED);  // Set all LEDs to red
  strip.show();     // Display the change
}

// Helper function to set all LEDs to a specific color
void setAllLEDs(uint32_t color) {
  for (int i = 0; i < NUM_LEDS; i++) {
    strip.setPixelColor(i, color);
  }
}
