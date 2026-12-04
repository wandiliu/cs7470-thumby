#include "stubs/Thumby.h"
#include <cstdio>
uint32_t fakeNow = 0;
#include "../ThumbyFlappyBird.ino"

int main() {
  setup();
  assert(thumby.started && thumby.frames == 1);
  assert(game.phase == flappy::Phase::Title);
  assert(game.mode == flappy::Mode::Classic);
  int lit = 0;
  for (unsigned char byte : thumby.display) if (byte) ++lit;
  assert(lit > 20);
  const uint32_t before = game.ticks;
  fakeNow = 1; loop();
  assert(game.ticks == before);

  thumby.buttons = BUTTON_R;
  fakeNow = 33; loop();
  assert(game.phase == flappy::Phase::Title && game.mode == flappy::Mode::Improved);
  assert(game.pipeSpacing() == flappy::ImprovedPipeSpacing);

  thumby.buttons = 0;
  fakeNow = 66; loop();
  thumby.buttons = BUTTON_A;
  fakeNow = 99; loop();
  assert(game.phase == flappy::Phase::Playing && game.mode == flappy::Mode::Improved);
  assert(thumby.frequency == 3000 && thumby.tones == 1);

  thumby.buttons = 0;
  fakeNow = 132; loop();
  assert(thumby.frequency == 0 && thumby.tones == 1);
  thumby.buttons = BUTTON_U;
  fakeNow = 165; loop();
  assert(game.velocityQ == -276 && thumby.frequency == 3000);

  thumby.buttons = 0;
  game.birdYQ = (flappy::GroundY - flappy::BirdH) * flappy::Scale;
  game.velocityQ = flappy::Scale;
  fakeNow = 198; loop();
  assert(game.phase == flappy::Phase::GameOver);
  assert(thumby.frequency == 2000 && thumby.duty == 32768);
  for (int i = 0; i < 30; ++i) { fakeNow += 33; loop(); }
  assert(game.phase == flappy::Phase::GameOver);
  assert(thumby.frequency == 0);

  thumby.buttons = BUTTON_D;
  fakeNow += 33; loop();
  assert(game.phase == flappy::Phase::GameOver && game.gameOverPage == 1);
  thumby.buttons = 0;
  fakeNow += 33; loop();
  thumby.buttons = BUTTON_A;
  fakeNow += 33; loop();
  assert(game.phase == flappy::Phase::Playing && game.score == 0);
  assert(thumby.frequency == 3000);
  assert(thumby.frames > 30);
  std::puts("PASS mode selector, D-pad input, game-over metrics, sound, and restart");
}
