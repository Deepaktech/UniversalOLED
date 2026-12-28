#pragma once
#include <Arduino.h>
#include "OLEDDriver.h"
#include "SSD1306_I2C.h"
#include "SH1106_I2C.h"

// Compatibility wrapper for the original 0.1.x API.
// New sketches should instantiate SSD1306_I2C or SH1106_I2C directly.
class OLEDI2C : public OLEDDriver {
public:
  OLEDI2C(TwoWire& wire, uint8_t address, uint16_t width, uint16_t height,
          bool sh1106 = false, int8_t resetPin = -1);
  bool begin() override;
  bool flush(const uint8_t* buffer, size_t length,
             uint8_t firstPage, uint8_t pageCount) override;
  uint16_t width() const override;
  uint16_t height() const override;
private:
  bool _sh1106;
  SSD1306_I2C _ssd1306;
  SH1106_I2C _sh1106Driver;
};
