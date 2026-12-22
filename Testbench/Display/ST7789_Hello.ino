#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_ST7789.h>

// Colors
#define WHITE 0xFFFF
#define BLACK 0x0000
#define CYAN  0x07FF

// Resolution
#define WIDTH  240
#define HEIGHT 240

// Text size
#define TXT_SIZE 4

// Pins (SDA -> D10 and SCL -> D8 are the hardware SPI defaults)
enum GFX_PINS : int8_t {
  TFT_CS  = -1,   // no CS pin on this module
  TFT_DC  = D0,
  TFT_RST = D1
};

// Hardware SPI constructor
Adafruit_ST7789 display(TFT_CS, TFT_DC, TFT_RST);

void setup() {
  display.init(WIDTH, HEIGHT, SPI_MODE3);

  // Clear the screen
  display.fillScreen(BLACK);

  // Start at the top left corner
  display.setCursor(0, 0);

  // Cyan text on a black background
  display.setTextColor(CYAN, BLACK);

  display.setTextSize(TXT_SIZE);

  display.print("Hello, World!");
}

void loop() {
  // Nothing to do, the message stays on screen
}