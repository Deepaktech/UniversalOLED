#include "SH1106_I2C.h"

SH1106_I2C::SH1106_I2C(TwoWire& wire, uint8_t address,
                       uint16_t width, uint16_t height, int8_t resetPin)
  : OLEDI2CBase(wire, address, width, height, resetPin) {}

bool SH1106_I2C::initializeController() {
  const uint8_t compins = (_height == 64) ? 0x12 : 0x02;

  // Configure timing, scan direction and analog levels while display is off.
  const uint8_t setupSequence[] = {
    0xAE,                         // Display OFF
    0xD5, 0x80,                   // Display clock
    0xA8, (uint8_t)(_height - 1), // Multiplex ratio
    0xD3, 0x00,                   // Display offset
    0x40,                         // Start line
    0xA1,                         // Segment remap
    0xC8,                         // COM scan direction
    0xDA, compins,                // COM pin configuration
    0x81, 0x80,                   // Contrast
    0xD9, 0x1F,                   // Pre-charge period
    0xDB, 0x40                    // VCOM deselect level
  };

  if (!sendCommands(setupSequence, sizeof(setupSequence))) return false;

  // SH1106 internal DC-DC converter enable; allow VPP to stabilize.
  const uint8_t dcDcSequence[] = { 0xAD, 0x8B };
  if (!sendCommands(dcDcSequence, sizeof(dcDcSequence))) return false;
  delay(100);

  if (!command(0xA4)) return false; // Resume display from RAM
  if (!command(0xA6)) return false; // Normal display
  if (!command(0xAF)) return false; // Display ON
  delay(150);

  return true;
}
