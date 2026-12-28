#pragma once

#include <Arduino.h>
#include <Print.h>
#include "drivers/OLEDDriver.h"

class UniversalOLED : public Print {
public:
  explicit UniversalOLED(OLEDDriver& driver);

  bool begin();
  void clear();
  bool display();

  uint16_t width() const;
  uint16_t height() const;
  bool isReady() const;

  void drawPixel(int16_t x, int16_t y, bool on = true);
  void drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool on = true);
  void drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool on = true);
  void fillRect(int16_t x, int16_t y, int16_t w, int16_t h, bool on = true);

  void setCursor(int16_t x, int16_t y);
  void setTextSize(uint8_t size);
  void setTextColor(bool foreground = true);

  size_t write(uint8_t value) override;

private:
  OLEDDriver& _driver;
  uint8_t* _buffer;
  size_t _bufferSize;
  int16_t _cursorX;
  int16_t _cursorY;
  uint8_t _textSize;
  bool _textColor;
  bool _ready;

  void drawChar(int16_t x, int16_t y, char c);
};
