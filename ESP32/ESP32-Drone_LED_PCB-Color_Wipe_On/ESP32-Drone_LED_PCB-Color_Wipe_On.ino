#include <Adafruit_NeoPixel.h>

#define LED_PIN    17     // Pin connected to the data input of the LED strip
#define LED_COUNT  20     // Number of LEDs in the strip

#define STATIC_PIN 18     // GPIO pin for static color mode
#define WIPE_PIN   20     // GPIO pin for Color Wipe mode
#define COLOR_WHITE_PIN 0 // GPIO pin for setting color to white
#define COLOR_RED_PIN   1 // GPIO pin for setting color to red
#define COLOR_GREEN_PIN 2 // GPIO pin for setting color to green
#define COLOR_BLUE_PIN 21 // GPIO pin for setting color to blue
#define OFF_PIN 16        // GPIO pin to turn off LEDs for 30 seconds

Adafruit_NeoPixel strip = Adafruit_NeoPixel(LED_COUNT, LED_PIN, NEO_GRB + NEO_KHZ800);

enum Pattern { STATIC, COLOR_WIPE, OFF };
Pattern currentPattern = STATIC;
Pattern previousPattern = STATIC;

uint32_t currentColor = strip.Color(255, 255, 255); // Default color white
uint32_t previousColor = strip.Color(255, 255, 255); // Default color white
bool wipeInProgress = false;

const uint32_t colors[] = {
  strip.Color(255, 0, 0), // Red
  strip.Color(0, 255, 0), // Green
  strip.Color(0, 0, 255), // Blue
  strip.Color(255, 255, 0), // Yellow
  strip.Color(0, 255, 255), // Cyan
  strip.Color(255, 0, 255)  // Magenta
};
const int numColors = sizeof(colors) / sizeof(colors[0]);
int colorIndex = 0;

unsigned long lastChangeTime = 0;
const unsigned long wipeInterval = 0; // Interval to change colors (in milliseconds)

unsigned long offStartTime = 0;
const unsigned long OFF_DURATION = 5000; // 30 seconds

void setup() {
  strip.begin();
  strip.show(); // Initialize all pixels to 'off'

  pinMode(STATIC_PIN, INPUT_PULLUP);
  pinMode(WIPE_PIN, INPUT_PULLUP);
  pinMode(COLOR_WHITE_PIN, INPUT_PULLUP);
  pinMode(COLOR_RED_PIN, INPUT_PULLUP);
  pinMode(COLOR_GREEN_PIN, INPUT_PULLUP);
  pinMode(COLOR_BLUE_PIN, INPUT_PULLUP);
  pinMode(OFF_PIN, INPUT_PULLUP);
}

void loop() {
  // Handle OFF pin logic
  if (digitalRead(OFF_PIN) == LOW) {
    previousPattern = currentPattern;
    previousColor = currentColor;
    currentPattern = OFF;
    offStartTime = millis(); // Record the time when LEDs were turned off
    fillColor(strip.Color(0, 0, 0)); // Ensure LEDs are turned off
    return; // Skip the rest of the loop while LEDs are off
  }

  // Restore from OFF state after 30 seconds
  if (currentPattern == OFF && millis() - offStartTime >= OFF_DURATION) {
    currentPattern = previousPattern; // Restore previous pattern
    currentColor = previousColor;     // Restore previous color
    fillColor(currentColor);          // Apply the previous color

    // Handle pattern restoration
    if (currentPattern == COLOR_WIPE) {
      wipeInProgress = true; // Resume color wipe pattern if it was active
      lastChangeTime = millis(); // Reset the last change time for color wipe
    }
  }

  // Handle STATIC mode
  if (digitalRead(STATIC_PIN) == LOW) {
    currentPattern = STATIC;
    wipeInProgress = false; // Stop any ongoing color wipe
  }

  // Handle color changes
  if (digitalRead(COLOR_WHITE_PIN) == LOW) {
    currentColor = strip.Color(255, 255, 255); // White
  }
  if (digitalRead(COLOR_RED_PIN) == LOW) {
    currentColor = strip.Color(255, 0, 0); // Red
  }
  if (digitalRead(COLOR_GREEN_PIN) == LOW) {
    currentColor = strip.Color(0, 255, 0); // Green
  }
  if (digitalRead(COLOR_BLUE_PIN) == LOW) {
    currentColor = strip.Color(0, 0, 255); // Blue
  }

  // Handle COLOR_WIPE mode
  if (digitalRead(WIPE_PIN) == LOW) {
    currentPattern = COLOR_WIPE;
    wipeInProgress = true; // Start the color wipe pattern
    lastChangeTime = millis(); // Update the last change time
  }

  // Update LEDs based on the current pattern
  if (currentPattern == STATIC) {
    fillColor(currentColor);
  } else if (currentPattern == COLOR_WIPE) {
    if (wipeInProgress) {
      colorWipe();
      wipeInProgress = false; // Stop the color wipe pattern
      lastChangeTime = millis(); // Update the last change time
    }
    
    // Automatically start a new color wipe after the interval
    if (millis() - lastChangeTime >= wipeInterval) {
      currentPattern = COLOR_WIPE;
      wipeInProgress = true;
      colorIndex = (colorIndex + 1) % numColors; // Move to the next color
      lastChangeTime = millis(); // Update the last change time
    }
  }
}

void fillColor(uint32_t color) {
  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, color);
  }
  strip.show();
}

void colorWipe() {
  uint32_t color = colors[colorIndex]; // Get the current color from the sequence

  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, color);
    strip.show();
    delay(50); // Speed of color wipe
  }
  for (int i = 0; i < LED_COUNT; i++) {
    strip.setPixelColor(i, strip.Color(0, 0, 0)); // Turn off LEDs
    strip.show();
    delay(50); // Speed of color wipe
  }
}
