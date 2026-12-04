#ifndef THUMBY_FLAPPY_CANVAS_H
#define THUMBY_FLAPPY_CANVAS_H

#include <stdint.h>
#include <string.h>

namespace flappy {

// SSD1306 page layout: 72 columns, five rows of eight vertical pixels.
class Canvas {
public:
  uint8_t data[360];

  Canvas() { clear(); }

  void clear() { memset(data, 0, sizeof(data)); }

  void pixel(int x, int y, bool on = true) {
    if (x < 0 || x >= 72 || y < 0 || y >= 40) return;
    const int index = x + (y / 8) * 72;
    const uint8_t bit = static_cast<uint8_t>(1u << (y % 8));
    if (on) data[index] |= bit;
    else data[index] &= static_cast<uint8_t>(~bit);
  }

  void rect(int x, int y, int w, int h, bool fill = false, bool on = true) {
    if (w <= 0 || h <= 0) return;
    for (int dy = 0; dy < h; ++dy) {
      for (int dx = 0; dx < w; ++dx) {
        if (fill || dy == 0 || dy == h - 1 || dx == 0 || dx == w - 1)
          pixel(x + dx, y + dy, on);
      }
    }
  }

  static int textWidth(const char* s, int scale = 1) {
    if (!s || !*s || scale < 1) return 0;
    int n = 0;
    while (s[n]) ++n;
    return (n * 4 - 1) * scale;
  }

  void text(int x, int y, const char* s, int scale = 1) {
    if (!s || scale < 1) return;
    while (*s) {
      const uint16_t bits = glyph(*s++);
      for (int row = 0; row < 5; ++row)
        for (int col = 0; col < 3; ++col)
          if (bits & (1u << (row * 3 + 2 - col)))
            rect(x + col * scale, y + row * scale, scale, scale, true);
      x += 4 * scale;
    }
  }

  // Fixed 8x8 glyphs for prominent, screen-wide status messages.
  void text8(int x, int y, const char* s) {
    if (!s) return;
    while (*s) {
      const uint8_t* glyphRows = glyph8(*s++);
      for (int row = 0; row < 8; ++row)
        for (int col = 0; col < 8; ++col)
          if (glyphRows[row] & static_cast<uint8_t>(1u << (7 - col)))
            pixel(x + col, y + row);
      x += 8;
    }
  }

  bool at(int x, int y) const {
    if (x < 0 || x >= 72 || y < 0 || y >= 40) return false;
    return (data[x + (y / 8) * 72] & (1u << (y % 8))) != 0;
  }
  static uint16_t glyphFor(char c) { return glyph(c); }
private:
  static const uint8_t* glyph8(char c) {
    static const uint8_t blank[8] = {0, 0, 0, 0, 0, 0, 0, 0};
    static const uint8_t a[8] = {0x18, 0x24, 0x42, 0x42, 0x7e, 0x42, 0x42, 0x00};
    static const uint8_t letterC[8] = {0x3c, 0x42, 0x40, 0x40, 0x40, 0x42, 0x3c, 0x00};
    static const uint8_t e[8] = {0x7e, 0x40, 0x40, 0x7c, 0x40, 0x40, 0x7e, 0x00};
    static const uint8_t g[8] = {0x3c, 0x42, 0x40, 0x5e, 0x42, 0x42, 0x3c, 0x00};
    static const uint8_t h[8] = {0x42, 0x42, 0x42, 0x7e, 0x42, 0x42, 0x42, 0x00};
    static const uint8_t i[8] = {0x3c, 0x18, 0x18, 0x18, 0x18, 0x18, 0x3c, 0x00};
    static const uint8_t m[8] = {0x42, 0x66, 0x5a, 0x5a, 0x42, 0x42, 0x42, 0x00};
    static const uint8_t o[8] = {0x3c, 0x42, 0x42, 0x42, 0x42, 0x42, 0x3c, 0x00};
    static const uint8_t r[8] = {0x7c, 0x42, 0x42, 0x7c, 0x48, 0x44, 0x42, 0x00};
    static const uint8_t s[8] = {0x3c, 0x42, 0x40, 0x3c, 0x02, 0x42, 0x3c, 0x00};
    static const uint8_t v[8] = {0x42, 0x42, 0x42, 0x42, 0x24, 0x24, 0x18, 0x00};
    static const uint8_t d0[8] = {0x3c, 0x42, 0x46, 0x4a, 0x52, 0x62, 0x3c, 0x00};
    static const uint8_t d1[8] = {0x18, 0x28, 0x48, 0x08, 0x08, 0x08, 0x7e, 0x00};
    static const uint8_t d2[8] = {0x3c, 0x42, 0x02, 0x0c, 0x30, 0x40, 0x7e, 0x00};
    static const uint8_t d3[8] = {0x3c, 0x42, 0x02, 0x1c, 0x02, 0x42, 0x3c, 0x00};
    static const uint8_t d4[8] = {0x0c, 0x14, 0x24, 0x44, 0x7e, 0x04, 0x04, 0x00};
    static const uint8_t d5[8] = {0x7e, 0x40, 0x7c, 0x02, 0x02, 0x42, 0x3c, 0x00};
    static const uint8_t d6[8] = {0x3c, 0x40, 0x7c, 0x42, 0x42, 0x42, 0x3c, 0x00};
    static const uint8_t d7[8] = {0x7e, 0x02, 0x04, 0x08, 0x10, 0x10, 0x10, 0x00};
    static const uint8_t d8[8] = {0x3c, 0x42, 0x42, 0x3c, 0x42, 0x42, 0x3c, 0x00};
    static const uint8_t d9[8] = {0x3c, 0x42, 0x42, 0x3e, 0x02, 0x02, 0x3c, 0x00};
    switch (c) {
      case 'A': return a; case 'C': return letterC; case 'E': return e; case 'G': return g;
      case 'H': return h; case 'I': return i;
      case 'M': return m; case 'O': return o; case 'R': return r;
      case 'S': return s; case 'V': return v;
      case '0': return d0; case '1': return d1; case '2': return d2;
      case '3': return d3; case '4': return d4; case '5': return d5;
      case '6': return d6; case '7': return d7; case '8': return d8;
      case '9': return d9; default: return blank;
    }
  }

  static constexpr uint16_t rows(int a, int b, int c, int d, int e) {
    return static_cast<uint16_t>(a | (b << 3) | (c << 6) | (d << 9) | (e << 12));
  }

  static uint16_t glyph(char c) {
    switch (c) {
      case 'A': return rows(2,5,7,5,5);
      case 'B': return rows(6,5,6,5,6);
      case 'C': return rows(3,4,4,4,3);
      case 'D': return rows(6,5,5,5,6);
      case 'E': return rows(7,4,6,4,7);
      case 'F': return rows(7,4,6,4,4);
      case 'G': return rows(3,4,5,5,3);
      case 'H': return rows(5,5,7,5,5);
      case 'I': return rows(7,2,2,2,7);
      case 'J': return rows(1,1,1,5,2);
      case 'K': return rows(5,5,6,5,5);
      case 'L': return rows(4,4,4,4,7);
      case 'M': return rows(5,7,7,5,5);
      case 'N': return rows(5,7,7,7,5);
      case 'O': return rows(2,5,5,5,2);
      case 'P': return rows(6,5,6,4,4);
      case 'Q': return rows(2,5,5,7,3);
      case 'R': return rows(6,5,6,5,5);
      case 'S': return rows(3,4,2,1,6);
      case 'T': return rows(7,2,2,2,2);
      case 'U': return rows(5,5,5,5,7);
      case 'V': return rows(5,5,5,5,2);
      case 'W': return rows(5,5,7,7,5);
      case 'X': return rows(5,5,2,5,5);
      case 'Y': return rows(5,5,2,2,2);
      case 'Z': return rows(7,1,2,4,7);
      case '0': return rows(7,5,5,5,7);
      case '1': return rows(2,6,2,2,7);
      case '2': return rows(6,1,2,4,7);
      case '3': return rows(6,1,2,1,6);
      case '4': return rows(5,5,7,1,1);
      case '5': return rows(7,4,6,1,6);
      case '6': return rows(3,4,7,5,7);
      case '7': return rows(7,1,2,2,2);
      case '8': return rows(7,5,7,5,7);
      case '9': return rows(7,5,7,1,6);
      case '/': return rows(1,1,2,4,4);
      case '<': return rows(1,2,4,2,1);
      case '>': return rows(4,2,1,2,4);
      case '!': return rows(2,2,2,0,2);
      case '-': return rows(0,0,7,0,0);
      case ':': return rows(0,2,0,2,0);
      case ' ': return 0;
      default: return rows(6,1,2,0,2);
    }
  }
};

} // namespace flappy
#endif
