#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SSD1306_I2C.h>

// For SH1106, replace the include and class with SH1106_I2C.
SSD1306_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();
  if (!display.begin(UniversalOLED::PAGE_BUFFER)) {
    while (true) delay(100);
  }

  display.firstPage();
  do {
    // Redraw the complete scene for each 8-pixel page.
    display.setCursor(0, 0);
    display.println("UNIVERSAL OLED");
    display.println("PAGE BUFFER");
    display.drawRect(0, 24, 128, 24);
    display.fillRect(4, 28, 72, 16);
  } while (display.nextPage());

  if (!display.lastTransferOK()) {
    // Handle an I2C transfer failure.
  }
}

void loop() {}
