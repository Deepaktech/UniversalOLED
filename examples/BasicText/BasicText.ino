#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SSD1306_I2C.h>

// For an SH1106 module, use SH1106_I2C instead.
SSD1306_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();
  if (!display.begin()) {
    while (true) delay(100);
  }

  display.clear();
  display.setCursor(0, 0);
  display.setTextSize(1);
  display.println("UNIVERSAL OLED");
  display.println("BY DEEPAK JHA");
  display.display();
}

void loop() {}
