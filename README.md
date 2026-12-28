# UniversalOLED

**A simple unified OLED library for Arduino-compatible boards.**  
Author: Deepak Jha · License: MIT

UniversalOLED provides one public API with modular display-controller drivers.

## Initial development scope

- SSD1306 and SH1106 monochrome I2C driver foundation
- Configurable display width, height and I2C address
- Drawing primitives and a compact starter text renderer
- ESP32, ESP8266, AVR Arduino and RP2040 architecture targets
- Full-frame and page-buffer rendering modes

## Full-frame mode

```cpp
#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

OLEDI2C hardware(Wire, 0x3C, 128, 64, false);
UniversalOLED display(hardware);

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

A 128x64 display uses 128 bytes for the active 8-pixel page rather than a 1024-byte full framebuffer.

```cpp
#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

OLEDI2C hardware(Wire, 0x3C, 128, 64, false);
UniversalOLED display(hardware);

void setup() {
  Wire.begin();
  if (!display.begin(UniversalOLED::PAGE_BUFFER)) while (true) delay(100);

  display.firstPage();
  do {
    // Draw the complete scene during every page pass.
    display.setCursor(0, 0);
    display.println("UNIVERSAL OLED");
    display.drawRect(0, 24, 120, 20);
    display.fillRect(4, 28, 70, 12);
  } while (display.nextPage());

  if (!display.lastTransferOK()) {
    // Handle an I2C transfer failure.
  }
}
void loop() {}
```

**Important:** Page-buffer applications must redraw the complete scene inside the do/while loop. Drawing operations are clipped to the current 8-pixel page. `nextPage()` transfers the current page, advances to the next page and clears the page buffer. It returns false after the last page.

## Buffer selection

- `display.begin()` uses full-frame mode by default.
- `display.begin(UniversalOLED::FULL_BUFFER)` selects full-frame mode.
- `display.begin(UniversalOLED::PAGE_BUFFER)` selects one-page mode.
- Full-frame mode uses `display.display()` to transfer the complete buffer.
- Page mode uses `firstPage()` and `nextPage()`.

## Current limitations

- Only I2C transport is implemented in this development branch.
- SSD1306/SH1106 command sequences and offsets still need physical validation.
- Controller-specific initialization is not yet fully separated.
- The starter font currently renders digits and uppercase A-Z; lowercase is converted to uppercase and unsupported symbols are blank.
- Full font coverage, bitmap helpers, scrolling, partial refresh and colour/grayscale controllers are planned.
- Page-buffer mode reduces RAM usage but does not replace physical display testing.
- A 128x64 framebuffer requires 1024 bytes; the page buffer requires 128 bytes.

## Development status

This is an early development branch. Selected AVR, ESP32, ESP8266 and RP2040 compile checks have been run on the full-frame examples. The page-buffer feature needs compilation validation on the target boards and physical OLED testing. Include board, controller, resolution and wiring when reporting issues.
