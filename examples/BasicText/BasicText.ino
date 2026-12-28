#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

// Change address/resolution/controller to match your module.
// Typical I2C addresses are 0x3C and 0x3D.
OLEDI2C oledHardware(Wire, 0x3C, 128, 64, false);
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
