#include "OLEDI2C.h"

OLEDI2C::OLEDI2C(TwoWire& wire, uint8_t address, uint16_t width,
                 uint16_t height, bool sh1106, int8_t resetPin)
  : _sh1106(sh1106),
    _ssd1306(wire, address, width, height, resetPin),
    _sh1106Driver(wire, address, width, height, resetPin) {}

bool OLEDI2C::begin() {
  return _sh1106 ? _sh1106Driver.begin() : _ssd1306.begin();
}

bool OLEDI2C::flush(const uint8_t* buffer, size_t length,
                    uint8_t firstPage, uint8_t pageCount) {
  return _sh1106
    ? _sh1106Driver.flush(buffer, length, firstPage, pageCount)
    : _ssd1306.flush(buffer, length, firstPage, pageCount);
}

uint16_t OLEDI2C::width() const {
  return _sh1106 ? _sh1106Driver.width() : _ssd1306.width();
}

uint16_t OLEDI2C::height() const {
  return _sh1106 ? _sh1106Driver.height() : _ssd1306.height();
}
