#pragma once

#include <Arduino.h>

class OLEDDriver {
public:
  virtual ~OLEDDriver() {}
  virtual bool begin() = 0;
  virtual bool flush(const uint8_t* buffer, size_t length) = 0;
  virtual uint16_t width() const = 0;
  virtual uint16_t height() const = 0;
};
