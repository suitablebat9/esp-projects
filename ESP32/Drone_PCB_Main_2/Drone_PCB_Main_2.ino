#include <Adafruit_NeoPixel.h>

#define LED_PIN1    17     // Pin connected to the data input of the first LED strip
#define LED_PIN2    16     // Pin connected to the data input of the second LED strip
#define LED_COUNT   20     // Number of LEDs in each strip

#define STATIC_PIN  18     // GPIO pin for static color mode
#define WIPE_PIN    20     // GPIO pin for Color Wipe mode
#define RUNNING_RANDOM_PIN 19 // GPIO pin for Running Random mode
#define RAINBOW_CYCLE_PIN  0 // GPIO pin for Rainbow Cycle mode
#define COLOR_WHITE_PIN 22  // GPIO pin for setting color to white
#define COLOR_RED_PIN   1  // GPIO pin for setting color to red
#define COLOR_GREEN_PIN 2  // GPIO pin for setting color to green
#define COLOR_BLUE_PIN  21 // GPIO pin for setting color to blue
#define TOUCH_PIN      23  // GPIO pin for touch input

Adafruit_NeoPixel strip1 = Adafruit_NeoPixel(LED_COUNT, LED_PIN1, NEO_GRB + NEO_KHZ800);
Adafruit_NeoPixel strip2 = Adafruit_NeoPixel(LED_COUNT, LED_PIN2, NEO_GRB + NEO_KHZ800);

enum Pattern { STATIC, COLOR_WIPE, RUNNING_RANDOM, RAINBOW_CYCLE };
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
  pinMode(RUNNING_RANDOM_PIN, INPUT_PULLUP);
  pinMode(RAINBOW_CYCLE_PIN, INPUT_PULLUP);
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

  if (digitalRead(RUNNING_RANDOM_PIN) == LOW) {
    currentPattern = RAINBOW_CYCLE;
  }

  if (digitalRead(RAINBOW_CYCLE_PIN) == LOW) {
    // Save the current state
    previousColor = currentColor;
    previousPattern = currentPattern;

    // Turn off the LEDs
    strip1.clear();
    strip2.clear();
    strip1.show();
    strip2.show();
    
    delay(18000000); // Wait for 5 hours
    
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
  } else if (currentPattern == RUNNING_RANDOM) {
    runningRandom();
  } else if (currentPattern == RAINBOW_CYCLE) {
    rainbowCycle();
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
}

void runningRandom() {
  for (int i = 0; i < LED_COUNT; i++) {
    uint8_t r, g, b;
    do {
      r = random(0, 256);
      g = random(0, 256);
      b = random(0, 256);
    } while (r == g && g == b); // Ensure the color is not white or shades of gray
    strip1.setPixelColor(i, strip1.Color(r, g, b));
    strip2.setPixelColor(i, strip2.Color(r, g, b));
  }
  strip1.show();
  strip2.show();
  delay(100); // Speed of running random
}

void rainbowCycle() {
  uint16_t i, j;

  for(j = 0; j < 256 * 5; j++) { // 5 cycles of all colors on the wheel
    for(i = 0; i < strip1.numPixels(); i++) {
      strip1.setPixelColor(i, Wheel(((i * 256 / strip1.numPixels()) + j) & 255));
      strip2.setPixelColor(i, Wheel(((i * 256 / strip2.numPixels()) + j) & 255));
    }
    strip1.show();
    strip2.show();
    delay(5); // Adjust to change speed
  }
}

// Input a value 0 to 255 to get a color value.
// The colours are a transition r - g - b - back to r.
uint32_t Wheel(byte WheelPos) {
  WheelPos = 255 - WheelPos;
  if(WheelPos < 85) {
    return strip1.Color(255 - WheelPos * 3, 0, WheelPos * 3);
  }
  if(WheelPos < 170) {
    WheelPos -= 85;
    return strip1.Color(0, WheelPos * 3, 255 - WheelPos * 3);
  }
  WheelPos -= 170;
  return strip1.Color(WheelPos * 3, 255 - WheelPos * 3, 0);
}
