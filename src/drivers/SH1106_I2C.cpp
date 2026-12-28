#include "SH1106_I2C.h"

SH1106_I2C::SH1106_I2C(TwoWire& wire, uint8_t address,
                       uint16_t width, uint16_t height, int8_t resetPin)
  : OLEDI2CBase(wire, address, width, height, resetPin) {}

bool SH1106_I2C::initializeController() {
  const uint8_t compins = (_height == 64) ? 0x12 : 0x02;
  // SH1106 has a distinct DC-DC control sequence and 132-column GDRAM.
  const uint8_t initSequence[] = {
    0xAE,
    0xAD, 0x8B,
    0xD5, 0x80,
    0xA8, (uint8_t)(_height - 1),
    0xD3, 0x00, 0x40,
    0xA1, 0xC8,
    0xDA, compins,
    0x81, 0x80,
    0xD9, 0x1F,
    0xDB, 0x40,
    0xA4, 0xA6, 0xAF
  };
  return sendCommands(initSequence, sizeof(initSequence));
}
