#include "SSD1306_I2C.h"

SSD1306_I2C::SSD1306_I2C(TwoWire& wire, uint8_t address,
                         uint16_t width, uint16_t height, int8_t resetPin)
  : OLEDI2CBase(wire, address, width, height, resetPin) {}

bool SSD1306_I2C::initializeController() {
  const uint8_t compins = (_height == 64) ? 0x12 : 0x02;
  // Page addressing mode is selected because flush() sets each page/column.
  const uint8_t initSequence[] = {
    0xAE, 0xD5, 0x80,
    0xA8, (uint8_t)(_height - 1),
    0xD3, 0x00, 0x40,
    0x8D, 0x14,
    0x20, 0x02,
    0xA1, 0xC8,
    0xDA, compins,
    0x81, 0x7F,
    0xD9, 0xF1,
    0xDB, 0x40,
    0xA4, 0xA6, 0xAF
  };
  return sendCommands(initSequence, sizeof(initSequence));
}
