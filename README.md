# UniversalOLED

A unified Arduino API for monochrome OLED displays.  
Author: Deepak Jha · License: MIT

## Development features

- Full-frame and 8-pixel page-buffer rendering.
- Separate SSD1306 and SH1106 I2C controller classes.
- Shared I2C transport and page transfer implementation.
- Configurable I2C address, display width and height.
- Drawing primitives and a starter text renderer.

## Choose your controller

SSD1306:
```cpp
#include <drivers/SSD1306_I2C.h>
SSD1306_I2C oled(Wire, 0x3C, 128, 64);
```

SH1106:
```cpp
#include <drivers/SH1106_I2C.h>
SH1106_I2C oled(Wire, 0x3C, 128, 64);
```

Both use the same UniversalOLED API:
```cpp
#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/SSD1306_I2C.h>

SSD1306_I2C oledHardware(Wire, 0x3C, 128, 64);
UniversalOLED display(oledHardware);

void setup() {
  Wire.begin();
  if (!display.begin()) while (true) delay(100);
  display.clear();
  display.setCursor(0, 0);
  display.println("HELLO OLED");
  display.display();
}
void loop() {}
```

## Page-buffer mode

A 128x64 display uses 128 bytes for one 8-pixel page instead of a 1024-byte full framebuffer.

```cpp
if (!display.begin(UniversalOLED::PAGE_BUFFER)) {
  while (true) delay(100);
}
display.firstPage();
do {
  // Redraw the complete screen on each page pass.
  display.setCursor(0, 0);
  display.println("UNIVERSAL OLED");
  display.drawRect(0, 24, 120, 20);
} while (display.nextPage());
```

Drawing uses absolute screen coordinates and is clipped to the current page. Page mode transfers every page in sequence. Full-frame mode remains the default.

## Legacy compatibility

The original `OLEDI2C` constructor remains available as a compatibility wrapper:
```cpp
OLEDI2C oldDriver(Wire, 0x3C, 128, 64, false); // false SSD1306, true SH1106
```
New sketches should use `SSD1306_I2C` or `SH1106_I2C` explicitly.

## Current limitations

- I2C only; SPI is planned.
- Physical OLED output has not yet been validated.
- Initial supported geometry is up to 128x64, with heights divisible by 8.
- The starter font renders digits and uppercase A-Z; lowercase is converted to uppercase and unsupported symbols are blank.
- These changes are on a development branch and are not a stable release.

## Development testing

The preceding page-buffer branch compiled example sketches for AVR, ESP32, ESP8266 and RP2040. Re-run all checks for this controller-driver branch. Physical tests are still required for each controller and supported resolution.
