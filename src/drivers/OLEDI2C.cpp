#include "OLEDI2C.h"

OLEDI2C::OLEDI2C(TwoWire& wire, uint8_t address, uint16_t width,
                 uint16_t height, bool sh1106, int8_t resetPin)
  : _wire(wire), _address(address), _width(width), _height(height),
    _sh1106(sh1106), _resetPin(resetPin) {}

bool OLEDI2C::command(uint8_t value) {
  _wire.beginTransmission(_address);
  _wire.write(0x00);
  _wire.write(value);
  return _wire.endTransmission() == 0;
}

bool OLEDI2C::commands(const uint8_t* values, size_t count) {
  for (size_t i = 0; i < count; ++i) {
    if (!command(values[i])) return false;
  }
  return true;
}

bool OLEDI2C::begin() {
  if (_width == 0 || _height == 0 || (_height % 8) != 0) return false;

  if (_resetPin >= 0) {
    pinMode(_resetPin, OUTPUT);
    digitalWrite(_resetPin, LOW);
    delay(10);
    digitalWrite(_resetPin, HIGH);
    delay(10);
  }

  const uint8_t common[] = {
    0xAE, 0xD5, 0x80, 0xA8, (uint8_t)(_height - 1),
    0xD3, 0x00, 0x40, 0x8D, 0x14, 0x20, 0x00,
    0xA1, 0xC8, 0xDA, (uint8_t)(_height == 64 ? 0x12 : 0x02),
    0x81, 0x7F, 0xD9, 0xF1, 0xDB, 0x40, 0xA4, 0xA6, 0xAF
  };

  if (!commands(common, sizeof(common))) return false;
  if (_sh1106 && !command(0xA1)) return false;
  return true;
}

bool OLEDI2C::flush(const uint8_t* buffer, size_t length,
                    uint8_t firstPage, uint8_t pageCount) {
  const uint8_t totalPages = (uint8_t)(_height / 8);
  if (!buffer || pageCount == 0 || firstPage >= totalPages ||
      (uint16_t)firstPage + pageCount > totalPages) return false;

  const size_t requiredLength = (size_t)_width * pageCount;
  if (length < requiredLength) return false;

  const uint8_t columnOffset = _sh1106 ? 2 : 0;

  for (uint8_t pageOffset = 0; pageOffset < pageCount; ++pageOffset) {
    const uint8_t page = (uint8_t)(firstPage + pageOffset);
    if (!command((uint8_t)(0xB0 + page))) return false;
    if (!command((uint8_t)(columnOffset & 0x0F))) return false;
    if (!command((uint8_t)(0x10 + (columnOffset >> 4)))) return false;

    uint16_t sent = 0;
    while (sent < _width) {
      _wire.beginTransmission(_address);
      _wire.write(0x40);
      uint8_t chunk = 0;
      while (sent < _width && chunk < 16) {
        const size_t index = (size_t)pageOffset * _width + sent;
        _wire.write(buffer[index]);
        ++sent;
        ++chunk;
      }
      if (_wire.endTransmission() != 0) return false;
    }
  }
  return true;
}
