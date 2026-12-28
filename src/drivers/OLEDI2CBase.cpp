#include "OLEDI2CBase.h"

OLEDI2CBase::OLEDI2CBase(TwoWire& wire, uint8_t address,
                         uint16_t width, uint16_t height, int8_t resetPin)
  : _wire(wire), _address(address), _width(width), _height(height),
    _resetPin(resetPin) {}

bool OLEDI2CBase::command(uint8_t value) {
  _wire.beginTransmission(_address);
  _wire.write((uint8_t)0x00);
  _wire.write(value);
  return _wire.endTransmission() == 0;
}

bool OLEDI2CBase::sendCommands(const uint8_t* values, size_t count) {
  if (!values && count != 0) return false;
  for (size_t i = 0; i < count; ++i) {
    if (!command(values[i])) return false;
  }
  return true;
}

bool OLEDI2CBase::begin() {
  // This initial driver targets common 128-column monochrome OLED modules.
  if (_address > 0x7F || _width == 0 || _width > 128 ||
      _height == 0 || _height > 64 || (_height % 8) != 0) return false;

  if (_resetPin >= 0) {
    pinMode(_resetPin, OUTPUT);
    digitalWrite(_resetPin, LOW);
    delay(10);
    digitalWrite(_resetPin, HIGH);
    delay(10);
  }
  return initializeController();
}

bool OLEDI2CBase::flush(const uint8_t* buffer, size_t length,
                        uint8_t firstPage, uint8_t pageCount) {
  const uint8_t totalPages = (uint8_t)(_height / 8);
  if (!buffer || pageCount == 0 || firstPage >= totalPages ||
      (uint16_t)firstPage + pageCount > totalPages) return false;

  const size_t requiredLength = (size_t)_width * pageCount;
  if (length < requiredLength) return false;

  const uint8_t offset = columnOffset();
  for (uint8_t pageOffset = 0; pageOffset < pageCount; ++pageOffset) {
    const uint8_t page = (uint8_t)(firstPage + pageOffset);
    if (!command((uint8_t)(0xB0 | page))) return false;
    if (!command((uint8_t)(0x00 | (offset & 0x0F)))) return false;
    if (!command((uint8_t)(0x10 | (offset >> 4)))) return false;

    uint16_t sent = 0;
    while (sent < _width) {
      _wire.beginTransmission(_address);
      _wire.write((uint8_t)0x40);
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
