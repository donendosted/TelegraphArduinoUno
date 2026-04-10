#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <Wire.h>

#define SCREEN_HEIGHT 32
#define SCREEN_WIDTH 128
#define SCREEN_ADDRESS 0x3C

const int irPin = 8;

int16_t x = 0;
const int16_t y = 20;  // baseline position (lower half of screen)

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

void setup () {
  if (!display.begin(SSD1306_SWITCHCAPVCC, SCREEN_ADDRESS)) {
    for (;;);
  }

  //display.clearDisplay();

  pinMode(irPin, INPUT);
}

void loop () {

  int irVal = !digitalRead(irPin);

  // draw baseline (always)
  display.drawPixel(x, y, SSD1306_WHITE);

  // draw spike when ON
  if (irVal == 1) {
    display.drawPixel(x, y - 3, SSD1306_WHITE);
    display.drawPixel(x, y - 4, SSD1306_WHITE); // make spike thicker
  }

  display.display();

  // move forward
  x++;

  // wrap around screen
  if (x >= SCREEN_WIDTH) {
    x = 0;
    display.clearDisplay();  // reset screen for next sweep
  }

  delay(10);
}