# UniversalOLED

**A simple unified OLED library for Arduino-compatible boards.**  
Author: Deepak Jha · License: MIT

UniversalOLED provides one public API with modular display-controller drivers.

## Initial development scope

- SSD1306 and SH1106 monochrome I2C driver foundation
- Configurable display width, height and I2C address
- Drawing primitives and a compact starter text renderer
- ESP32, ESP8266, AVR Arduino and RP2040 architecture targets

> Version 0.1.0 is an early development release. Hardware validation is still required.
> The included starter font currently renders digits and uppercase A-Z; unsupported
> characters are blank. The initial transport implementation is I2C only.

## Quick start

```cpp
#include <Wire.h>
#include <UniversalOLED.h>
#include <drivers/OLEDI2C.h>

OLEDI2C hardware(Wire, 0x3C, 128, 64, false); // false=SSD1306, true=SH1106
UniversalOLED display(hardware);

void setup() {
  Wire.begin();
  if (!display.begin()) {
    while (true) delay(100);
  }
  display.clear();
  display.setCursor(0, 0);
  display.println("HELLO OLED");
  display.display();
}
void loop() {}
```

## Current limitations

- Only I2C transport is implemented in this starter.
- SSD1306/SH1106 command sequences and offsets need validation against physical modules.
- Full font coverage, bitmap helpers, scrolling, partial refresh and colour/grayscale controllers are planned.
- A full framebuffer requires `width * height / 8` bytes (1024 bytes for 128x64).
- For AVR boards with limited SRAM, use a smaller display or a future page-buffer mode.

## Repository layout

- `src/UniversalOLED.h/.cpp`: public API and drawing engine
- `src/drivers/OLEDDriver.h`: controller/transport abstraction
- `src/drivers/OLEDI2C.h/.cpp`: initial I2C controller implementation
- `examples/`: starter sketches

## Before public release

Compile and test each target board and physical controller, add CI build checks,
complete the font system, document wiring, and review protocol/licensing details.
