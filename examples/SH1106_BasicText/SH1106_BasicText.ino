#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SH1106_I2C.h>

SH1106_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();

  if (!display.begin()) {
    while (true) delay(100);
  }

  display.clear();
  display.setCursor(0, 0);
  display.println("SH1106 DISPLAY");
  display.println("UNIVERSAL OLED");
  display.drawRect(0, 32, 120, 24);
  display.display();
}

void loop() {}
