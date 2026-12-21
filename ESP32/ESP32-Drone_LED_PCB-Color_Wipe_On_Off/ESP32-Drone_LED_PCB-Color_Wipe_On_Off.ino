#include <Adafruit_NeoPixel.h>

#define LED_PIN1    17     // Pin connected to the data input of the first LED strip
#define LED_PIN2    16      // Pin connected to the data input of the second LED strip
#define LED_COUNT  20    // Number of LEDs in each strip

#define STATIC_PIN 18    // GPIO pin for static color mode
#define WIPE_PIN   20    // GPIO pin for Color Wipe mode
#define COLOR_WHITE_PIN 0 // GPIO pin for setting color to white
#define COLOR_RED_PIN   1 // GPIO pin for setting color to red
#define COLOR_GREEN_PIN 2 // GPIO pin for setting color to green
#define COLOR_BLUE_PIN 21 // GPIO pin for setting color to blue
#define TOUCH_PIN 23     // GPIO pin for touch input

Adafruit_NeoPixel strip1 = Adafruit_NeoPixel(LED_COUNT, LED_PIN1, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip2 = Adafruit_NeoPixel(LED_COUNT, LED_PIN2, NEO_GRB + NEO_KHZ800);

enum Pattern { STATIC, COLOR_WIPE };
Pattern currentPattern = STATIC;

uint32_t currentColor = strip1.Color(255, 255, 255); // Default color white
bool wipeInProgress = false;

// Array of colors for the color wipe pattern
const uint32_t colors[] = {
  strip1.Color(255, 0, 0), // Red
  strip1.Color(0, 255, 0), // Green
  strip1.Color(0, 0, 255), // Blue
  strip1.Color(255, 255, 0), // Yellow
  strip1.Color(0, 255, 255), // Cyan
  strip1.Color(255, 0, 255)  // Magenta
};
const int numColors = sizeof(colors) / sizeof(colors[0]);
int colorIndex = 0;

unsigned long lastChangeTime = 0;
const unsigned long wipeInterval = 0; // Interval to change colors (in milliseconds)

// Variables to store the previous state
uint32_t previousColor = strip1.Color(255, 255, 255); // Default color white
Pattern previousPattern = STATIC;

void setup() {
  strip1.begin();
  strip2.begin();
  strip1.show(); // Initialize all pixels to 'off'
  strip2.show(); // Initialize all pixels to 'off'

  pinMode(STATIC_PIN, INPUT_PULLUP);
  pinMode(WIPE_PIN, INPUT_PULLUP);
  pinMode(COLOR_WHITE_PIN, INPUT_PULLUP);
  pinMode(COLOR_RED_PIN, INPUT_PULLUP);
  pinMode(COLOR_GREEN_PIN, INPUT_PULLUP);
  pinMode(COLOR_BLUE_PIN, INPUT_PULLUP);
  pinMode(TOUCH_PIN, INPUT_PULLUP);
}

void loop() {
  if (digitalRead(STATIC_PIN) == LOW) {
    currentPattern = STATIC;
  }

  if (digitalRead(COLOR_WHITE_PIN) == LOW) {
    currentColor = strip1.Color(255, 255, 255); // White
  }
  if (digitalRead(COLOR_RED_PIN) == LOW) {
    currentColor = strip1.Color(255, 0, 0); // Red
  }
  if (digitalRead(COLOR_GREEN_PIN) == LOW) {
    currentColor = strip1.Color(0, 255, 0); // Green
  }
  if (digitalRead(COLOR_BLUE_PIN) == LOW) {
    currentColor = strip1.Color(0, 0, 255); // Blue
  }

  if (digitalRead(WIPE_PIN) == LOW) {
    currentPattern = COLOR_WIPE;
    wipeInProgress = true; // Start the color wipe pattern
  }

  if (digitalRead(TOUCH_PIN) == LOW) {
    // Save the current state
    previousColor = currentColor;
    previousPattern = currentPattern;

    // Turn off the LEDs
    strip1.clear();
    strip2.clear();
    strip1.show();
    strip2.show();
    
    delay(30000); // Wait for 30 seconds
    
    // Restore the previous state
    currentColor = previousColor;
    currentPattern = previousPattern;
    
    // Continue with the pattern
    if (currentPattern == STATIC) {
      fillColor(currentColor);
    } else if (currentPattern == COLOR_WIPE) {
      wipeInProgress = true;
      colorIndex = (colorIndex + 1) % numColors; // Move to the next color
      lastChangeTime = millis(); // Update the last change time
    }
  }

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
    strip1.setPixelColor(i, color);
    strip2.setPixelColor(i, color);
  }
  strip1.show();
  strip2.show();
}

void colorWipe() {
  uint32_t color = colors[colorIndex]; // Get the current color from the sequence

  for (int i = 0; i < LED_COUNT; i++) {
    strip1.setPixelColor(i, color);
    strip2.setPixelColor(i, color);
    strip1.show();
    strip2.show();
    delay(50); // Speed of color wipe
  }
  for (int i = 0; i < LED_COUNT; i++) {
    strip1.setPixelColor(i, strip1.Color(0, 0, 0)); // Turn off LEDs
    strip2.setPixelColor(i, strip2.Color(0, 0, 0)); // Turn off LEDs
    strip1.show();
    strip2.show();
    delay(50); // Speed of color wipe
  }
}
