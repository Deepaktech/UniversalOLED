#pragma once
#include "OLEDI2CBase.h"

class SSD1306_I2C : public OLEDI2CBase {
public:
  SSD1306_I2C(TwoWire& wire, uint8_t address = 0x3C,
              uint16_t width = 128, uint16_t height = 64,
              int8_t resetPin = -1);
protected:
  bool initializeController() override;
  uint8_t columnOffset() const override { return 0; }
};
