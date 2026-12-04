#include "../Canvas.h"
#include <cassert>
#include <cstdio>

int main() {
  flappy::Canvas canvas;
  canvas.pixel(0, 0);
  canvas.pixel(71, 39);
  assert(canvas.data[0] == 1);
  assert(canvas.data[359] == 128);
  assert(canvas.at(0, 0));
  assert(canvas.at(71, 39));
  assert(!canvas.at(1, 0));
  canvas.pixel(0, 0, false);
  assert(!canvas.at(0, 0));
  canvas.pixel(-1, 10);
  canvas.pixel(72, 10);
  canvas.pixel(2, -1);
  canvas.pixel(2, 40);
  assert(!canvas.at(-1, 0));
  assert(!canvas.at(72, 0));
  canvas.clear();
  for (unsigned char byte : canvas.data) assert(byte == 0);
  std::puts("PASS canvas pixel layout, clipping, and clear");

  canvas.rect(-2, -2, 5, 5, true);
  assert(canvas.at(0, 0) && canvas.at(2, 2));
  assert(!canvas.at(3, 2));
  canvas.rect(0, 0, 3, 3, false, false);
  assert(!canvas.at(0, 0) && !canvas.at(2, 2));
  assert(canvas.at(1, 1));
  canvas.rect(1, 1, 1, 1, true, false);
  assert(!canvas.at(1, 1));
  canvas.rect(0, 0, 0, 2, true);
  canvas.rect(0, 0, 2, -1, true);
  for (unsigned char byte : canvas.data) assert(byte == 0);
  std::puts("PASS clipped filled/outline rectangles and erasing");

  assert(canvas.textWidth("") == 0);
  assert(canvas.textWidth("ABC") == 11);
  assert(canvas.textWidth("ABC", 2) == 22);
  assert(canvas.textWidth(nullptr) == 0);
  canvas.text(0, 0, "A");
  assert(!canvas.at(0, 0) && canvas.at(1, 0));
  assert(canvas.at(0, 2) && canvas.at(1, 2) && canvas.at(2, 2));
  canvas.clear();
  canvas.text(0, 0, "A", 2);
  assert(canvas.at(2, 0) && canvas.at(3, 1));
  assert(!canvas.at(1, 0));
  canvas.text(-2, -2, "A");
  canvas.text(71, 39, "Z");
  canvas.text(0, 0, nullptr);
  canvas.clear();
  canvas.text(0, 0, " ");
  for (unsigned char byte : canvas.data) assert(byte == 0);
  const char* alphabet = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789/!-:";
  for (const char* p = alphabet; *p; ++p) {
    canvas.clear();
    const char one[] = {*p, 0};
    canvas.text(0, 0, one);
    int lit = 0;
    for (unsigned char byte : canvas.data) if (byte) ++lit;
    assert(lit > 0);
  }
  std::puts("PASS readable 3x5 text, scaling, spacing, and clipping");
}
