#pragma once
#include <Arduino.h>
#include <Wire.h>
#include "OLEDDriver.h"

class OLEDI2C : public OLEDDriver {
public:
  OLEDI2C(TwoWire& wire, uint8_t address, uint16_t width, uint16_t height,
          bool sh1106 = false, int8_t resetPin = -1);
  bool begin() override;
  bool flush(const uint8_t* buffer, size_t length,
             uint8_t firstPage, uint8_t pageCount) override;
  uint16_t width() const override { return _width; }
  uint16_t height() const override { return _height; }

private:
  TwoWire& _wire;
  uint8_t _address;
  uint16_t _width;
  uint16_t _height;
  bool _sh1106;
  int8_t _resetPin;
  bool command(uint8_t value);
  bool commands(const uint8_t* values, size_t count);
};
