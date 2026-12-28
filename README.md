# UniversalOLED

A unified Arduino API for monochrome OLED displays.  
Author: Deepak Jha · License: MIT

## Development features

- Full-frame and 8-pixel page-buffer rendering.
- Separate SSD1306 and SH1106 I2C controller classes.
- Shared I2C transport and page transfer implementation.
- Configurable I2C address, display width and height.
- Drawing primitives and a starter text renderer.

## Select your controller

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

For SH1106, replace the SSD1306 header and class with SH1106_I2C.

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

Drawing uses absolute screen coordinates and is clipped to the current page. Page mode transfers pages in sequence. Full-frame mode remains the default.

## Examples

- `BasicText`: SSD1306 full-frame text
- `Graphics`: SSD1306 drawing primitives
- `PageBuffer`: SSD1306 page-buffer rendering
- `SH1106_BasicText`: SH1106 full-frame rendering
- `SH1106_PageBuffer`: SH1106 page-buffer rendering
- `LegacyCompatibility`: compile check for the original OLEDI2C constructor

## Legacy compatibility

The original `OLEDI2C` constructor remains available as a compatibility wrapper:
```cpp
OLEDI2C oldDriver(Wire, 0x3C, 128, 64, false); // false SSD1306, true SH1106
```
New sketches should use `SSD1306_I2C` or `SH1106_I2C` explicitly.

## Hardware modules reported tested by the maintainer

- 0.96-inch, 4-pin I2C/IIC OLED module.
- 0.91-inch, 128x32 blue, 4-pin I2C/IIC OLED module.

These are module-format descriptions, not confirmed controller identifications.
The driver class used for each physical test should be recorded when known.
Display size, colour, connector and I2C address alone do not reliably identify
the controller.

## Current limitations

- I2C only; SPI is planned.
- Initial supported geometry is up to 128x64, with heights divisible by 8.
- The starter font renders digits and uppercase A-Z; lowercase is converted to uppercase and unsupported symbols are blank.
- The maintainer reports the two OLED module types above working with the library. Exact controller/module and buffer-mode combinations should be documented as they are verified.
- Version 0.2.0 is a release candidate. Compilation and Arduino Lint checks have been run; physical validation of each explicit controller driver is still recommended before claiming universal controller compatibility.
- The ESP8266 compilation report shows high IRAM use; optimization remains a development item.

## Development testing

The maintainer's Arduino CLI test report records successful compilation runs across
Arduino Uno, Mega 2560, Nano, ESP32 DevKit, ESP8266 NodeMCU and Raspberry Pi Pico.
Compilation checks do not replace physical display testing.
