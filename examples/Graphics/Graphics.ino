#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SSD1306_I2C.h>

SSD1306_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();
  if (!display.begin()) while (true) delay(100);

  display.clear();
  display.drawRect(0, 0, 128, 64);
  display.drawLine(0, 0, 127, 63);
  display.fillRect(8, 42, 70, 8);
  display.setCursor(8, 12);
  display.print("HELLO OLED");
  display.display();
}

void loop() {}
