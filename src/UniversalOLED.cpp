#include "UniversalOLED.h"
#include <stdlib.h>
#include <string.h>

UniversalOLED::UniversalOLED(OLEDDriver& driver)
  : _driver(driver), _buffer(NULL), _bufferSize(0),
    _cursorX(0), _cursorY(0), _textSize(1), _textColor(true),
    _ready(false), _bufferMode(FULL_BUFFER), _currentPage(0),
    _pageActive(false), _lastTransferOK(false) {}

UniversalOLED::~UniversalOLED() {
  free(_buffer);
}

bool UniversalOLED::begin(BufferMode mode) {
  _ready = false;
  _pageActive = false;
  _lastTransferOK = false;

  if (_buffer) {
    free(_buffer);
    _buffer = NULL;
  }
  _bufferSize = 0;

  if (_driver.width() == 0 || _driver.height() == 0 ||
      (_driver.height() % 8) != 0) {
    return false;
  }

  _bufferMode = mode;
  const size_t pageCount = (size_t)(_driver.height() / 8);
  _bufferSize = (size_t)_driver.width() *
                (mode == PAGE_BUFFER ? 1U : pageCount);

  _buffer = (uint8_t*)malloc(_bufferSize);
  if (!_buffer) {
    _bufferSize = 0;
    return false;
  }

  memset(_buffer, 0, _bufferSize);
  _ready = _driver.begin();
  _lastTransferOK = _ready;
  return _ready;
}

void UniversalOLED::clear() {
  if (_buffer) memset(_buffer, 0, _bufferSize);
  _cursorX = 0;
  _cursorY = 0;
}

bool UniversalOLED::display() {
  if (!_ready || !_buffer) return false;

  if (_bufferMode == PAGE_BUFFER) {
    if (!_pageActive) return false;
    _lastTransferOK = _driver.flush(_buffer, _bufferSize, _currentPage, 1);
  } else {
    const uint8_t pages = (uint8_t)(height() / 8);
    _lastTransferOK = _driver.flush(_buffer, _bufferSize, 0, pages);
  }
  return _lastTransferOK;
}

bool UniversalOLED::firstPage() {
  if (!_ready || !_buffer || _bufferMode != PAGE_BUFFER) return false;
  _currentPage = 0;
  _pageActive = true;
  clear();
  return true;
}

bool UniversalOLED::nextPage() {
  if (!_ready || !_buffer || _bufferMode != PAGE_BUFFER || !_pageActive) {
    return false;
  }

  _lastTransferOK = _driver.flush(_buffer, _bufferSize, _currentPage, 1);
  if (!_lastTransferOK) {
    _pageActive = false;
    return false;
  }

  ++_currentPage;
  if (_currentPage >= (uint8_t)(height() / 8)) {
    _pageActive = false;
    return false;
  }

  clear();
  return true;
}

uint16_t UniversalOLED::width() const { return _driver.width(); }
uint16_t UniversalOLED::height() const { return _driver.height(); }
bool UniversalOLED::isReady() const { return _ready; }
bool UniversalOLED::isPageBufferMode() const { return _bufferMode == PAGE_BUFFER; }
bool UniversalOLED::lastTransferOK() const { return _lastTransferOK; }

void UniversalOLED::drawPixel(int16_t x, int16_t y, bool on) {
  if (!_buffer || x < 0 || y < 0 || x >= width() || y >= height()) return;

  size_t index;
  if (_bufferMode == PAGE_BUFFER) {
    if (!_pageActive || (uint8_t)(y / 8) != _currentPage) return;
    index = (size_t)x;
  } else {
    index = (size_t)x + (size_t)(y / 8) * width();
  }

  const uint8_t mask = (uint8_t)(1U << (y & 7));
  if (on) _buffer[index] |= mask;
  else _buffer[index] &= (uint8_t)~mask;
}

void UniversalOLED::drawLine(int16_t x0, int16_t y0, int16_t x1, int16_t y1, bool on) {
  const int16_t dx = abs(x1 - x0), sx = x0 < x1 ? 1 : -1;
  const int16_t dy = -abs(y1 - y0), sy = y0 < y1 ? 1 : -1;
  int16_t err = dx + dy;
  while (true) {
    drawPixel(x0, y0, on);
    if (x0 == x1 && y0 == y1) break;
    const int16_t e2 = 2 * err;
    if (e2 >= dy) { err += dy; x0 += sx; }
    if (e2 <= dx) { err += dx; y0 += sy; }
  }
}

void UniversalOLED::drawRect(int16_t x, int16_t y, int16_t w, int16_t h, bool on) {
  if (w <= 0 || h <= 0) return;
  drawLine(x, y, x + w - 1, y, on);
  drawLine(x, y + h - 1, x + w - 1, y + h - 1, on);
  drawLine(x, y, x, y + h - 1, on);
  drawLine(x + w - 1, y, x + w - 1, y + h - 1, on);
}

void UniversalOLED::fillRect(int16_t x, int16_t y, int16_t w, int16_t h, bool on) {
  if (w <= 0 || h <= 0) return;
  for (int16_t yy = y; yy < y + h; ++yy)
    drawLine(x, yy, x + w - 1, yy, on);
}

void UniversalOLED::setCursor(int16_t x, int16_t y) {
  _cursorX = x;
  _cursorY = y;
}
void UniversalOLED::setTextSize(uint8_t size) { _textSize = size ? size : 1; }
void UniversalOLED::setTextColor(bool foreground) { _textColor = foreground; }

// Compact built-in 5x7 font for digits and uppercase A-Z.
// Lowercase letters are rendered as uppercase in this starter release.
static const uint8_t glyphs[][5] PROGMEM = {
  {0x3E,0x51,0x49,0x45,0x3E}, {0x00,0x42,0x7F,0x40,0x00},
  {0x42,0x61,0x51,0x49,0x46}, {0x21,0x41,0x45,0x4B,0x31},
  {0x18,0x14,0x12,0x7F,0x10}, {0x27,0x45,0x45,0x45,0x39},
  {0x3C,0x4A,0x49,0x49,0x30}, {0x01,0x71,0x09,0x05,0x03},
  {0x36,0x49,0x49,0x49,0x36}, {0x06,0x49,0x49,0x29,0x1E},
  {0x7E,0x11,0x11,0x11,0x7E}, {0x7F,0x49,0x49,0x49,0x36},
  {0x3E,0x41,0x41,0x41,0x22}, {0x7F,0x41,0x41,0x22,0x1C},
  {0x7F,0x49,0x49,0x49,0x41}, {0x7F,0x09,0x09,0x09,0x01},
  {0x3E,0x41,0x49,0x49,0x7A}, {0x7F,0x08,0x08,0x08,0x7F},
  {0x00,0x41,0x7F,0x41,0x00}, {0x20,0x40,0x41,0x3F,0x01},
  {0x7F,0x08,0x14,0x22,0x41}, {0x7F,0x40,0x40,0x40,0x40},
  {0x7F,0x02,0x0C,0x02,0x7F}, {0x7F,0x04,0x08,0x10,0x7F},
  {0x3E,0x41,0x41,0x41,0x3E}, {0x7F,0x09,0x09,0x09,0x06},
  {0x3E,0x41,0x51,0x21,0x5E}, {0x7F,0x09,0x19,0x29,0x46},
  {0x46,0x49,0x49,0x49,0x31}, {0x01,0x01,0x7F,0x01,0x01},
  {0x3F,0x40,0x40,0x40,0x3F}, {0x1F,0x20,0x40,0x20,0x1F},
  {0x3F,0x40,0x38,0x40,0x3F}, {0x63,0x14,0x08,0x14,0x63},
  {0x07,0x08,0x70,0x08,0x07}, {0x61,0x51,0x49,0x45,0x43}
};

void UniversalOLED::drawChar(int16_t x, int16_t y, char c) {
  if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
  if (c >= '0' && c <= '9') {
    const uint8_t idx = (uint8_t)(c - '0');
    for (uint8_t col = 0; col < 5; ++col) {
      uint8_t bits = pgm_read_byte(&glyphs[idx][col]);
      for (uint8_t row = 0; row < 7; ++row)
        if (bits & (1U << row))
          fillRect(x + col * _textSize, y + row * _textSize,
                   _textSize, _textSize, _textColor);
    }
  } else if (c >= 'A' && c <= 'Z') {
    const uint8_t idx = (uint8_t)(10 + c - 'A');
    for (uint8_t col = 0; col < 5; ++col) {
      uint8_t bits = pgm_read_byte(&glyphs[idx][col]);
      for (uint8_t row = 0; row < 7; ++row)
        if (bits & (1U << row))
          fillRect(x + col * _textSize, y + row * _textSize,
                   _textSize, _textSize, _textColor);
    }
  }
}

size_t UniversalOLED::write(uint8_t value) {
  if (value == '\n') {
    _cursorX = 0;
    _cursorY += 8 * _textSize;
    return 1;
  }
  if (value == '\r') return 1;
  if (_cursorX + 6 * _textSize > width()) {
    _cursorX = 0;
    _cursorY += 8 * _textSize;
  }
  if (_cursorY + 7 * _textSize <= height())
    drawChar(_cursorX, _cursorY, (char)value);
  _cursorX += 6 * _textSize;
  return 1;
}
