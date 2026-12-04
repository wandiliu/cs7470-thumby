#ifndef FLAPPY_TEST_THUMBY_H
#define FLAPPY_TEST_THUMBY_H
#include <stdint.h>
#include <cstring>
#include <cassert>
#define BUTTON_A 0x20
#define BUTTON_B 0x10
#define BUTTON_L 0x01
#define BUTTON_R 0x02
#define BUTTON_U 0x04
#define BUTTON_D 0x08
extern uint32_t fakeNow;
inline uint32_t millis() { return fakeNow; }
inline uint32_t micros() { return fakeNow * 1000 + 123; }
inline void delay(uint32_t ms) { fakeNow += ms; }

struct Thumby {
  bool started = false;
  uint8_t buttons = 0;
  unsigned frames = 0;
  unsigned tones = 0;
  unsigned frequency = 0;
  uint16_t duty = 0;
  uint8_t display[360] = {};
  void begin() { started = true; }
  bool isPressed(uint8_t mask) const { return (buttons & mask) != 0; }
  void writeBuffer(uint8_t* data, int length) {
    assert(length == 360); std::memcpy(display, data, 360); ++frames;
  }
  void play(unsigned hz, uint16_t pwmDuty = 32768) {
    assert(hz >= 2000); frequency = hz; duty = pwmDuty; ++tones;
  }
  void stopPlay() { frequency = 0; }
};
#endif
