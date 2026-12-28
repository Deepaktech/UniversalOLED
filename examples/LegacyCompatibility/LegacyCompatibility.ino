#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

// Compatibility example for sketches using the original 0.1.x constructor.
// false selects SSD1306; true selects SH1106.
OLEDI2C oledHardware(Wire, 0x3C, 128, 64, false);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();
  if (!display.begin()) {
    while (true) delay(100);
  }
  display.clear();
  display.setCursor(0, 0);
  display.println("LEGACY API");
  display.display();
}

void loop() {}
