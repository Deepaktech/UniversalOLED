#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SH1106_I2C.h>

SH1106_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();

  if (!display.begin(UniversalOLED::PAGE_BUFFER)) {
    while (true) delay(100);
  }

  display.firstPage();
  do {
    // Redraw the complete scene for each page.
    display.setCursor(0, 0);
    display.println("SH1106 PAGE MODE");
    display.drawRect(0, 24, 128, 24);
    display.fillRect(4, 28, 72, 16);
  } while (display.nextPage());

  if (!display.lastTransferOK()) {
    // Handle I2C transfer error.
  }
}

void loop() {}
