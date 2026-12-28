#pragma once
#include <Arduino.h>

class OLEDDriver {
public:
  virtual ~OLEDDriver() {}
  virtual bool begin() = 0;
  // buffer stores pageCount consecutive pages starting at firstPage.
  // Each page is width() bytes, with vertical pixels packed per byte.
  virtual bool flush(const uint8_t* buffer, size_t length,
                     uint8_t firstPage, uint8_t pageCount) = 0;
  virtual uint16_t width() const = 0;
  virtual uint16_t height() const = 0;
};
