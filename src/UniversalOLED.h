#pragma once
#include <Arduino.h>
#include <Print.h>
#include "drivers/OLEDDriver.h"

class UniversalOLED : public Print {
public:
  enum BufferMode : uint8_t { FULL_BUFFER = 0, PAGE_BUFFER = 1 };

  explicit UniversalOLED(OLEDDriver& driver);
  ~UniversalOLED();
  UniversalOLED(const UniversalOLED&) = delete;
  UniversalOLED& operator=(const UniversalOLED&) = delete;

  bool begin(BufferMode mode = FULL_BUFFER);
  void clear();
  bool display();
  bool firstPage();
  bool nextPage();

  uint16_t width() const;
  uint16_t height() const;
  bool isReady() const;
  bool isPageBufferMode() const;
  bool lastTransferOK() const;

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
  int16_t _cursorX, _cursorY;
  uint8_t _textSize;
  bool _textColor, _ready;
  BufferMode _bufferMode;
  uint8_t _currentPage;
  bool _pageActive, _lastTransferOK;
  void drawChar(int16_t x, int16_t y, char c);
};
