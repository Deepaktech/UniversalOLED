#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

OLEDI2C oledHardware(Wire, 0x3C, 128, 64, false); // false = SSD1306
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();

  // 128x64 uses 128 bytes of drawing buffer in page mode.
  if (!display.begin(UniversalOLED::PAGE_BUFFER)) {
    while (true) delay(100);
  }

  display.firstPage();
  do {
    // Redraw the complete screen during every page pass.
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println("UNIVERSAL OLED");
    display.println("PAGE BUFFER MODE");
    display.drawRect(0, 24, 128, 24);
    display.fillRect(4, 28, 72, 16);
    display.drawLine(0, 63, 127, 40);
  } while (display.nextPage());

  if (!display.lastTransferOK()) {
    // Add application-specific I2C error handling here.
  }
}

void loop() {}
