#include "../Render.h"
#include <cassert>
#include <cstdio>
#include <cstring>

int main() {
  flappy::Canvas canvas;
  flappy::Game game;
  std::memset(canvas.data, 255, sizeof(canvas.data));
  flappy::render(canvas, game);
  assert(canvas.at(0, flappy::ClassicGroundY));
  assert(!canvas.at(0, 10));
  assert(canvas.at(13, 1));
  int titlePixels = 0;
  for (int y = 3; y < 25; ++y)
    for (int x = 12; x < 59; ++x)
      if (canvas.at(x, y)) ++titlePixels;
  assert(titlePixels > 100);
  std::puts("PASS title frame, title text, cleared background, and ground");

  game.phase = flappy::Phase::Playing;
  game.birdYQ = 16 * flappy::Scale;
  game.pipes[0].xQ = 44 * flappy::Scale;
  game.pipes[1].xQ = 86 * flappy::Scale;
  game.pipes[0].gapTop = 8;
  game.score = 7;
  flappy::render(canvas, game);
  assert(canvas.at(45, 0));
  assert(canvas.at(44, 5));
  assert(canvas.at(44, 24));
  assert(!canvas.at(47, 16));
  assert(canvas.at(15, 16));
  assert(!canvas.at(18, 17));
  assert(canvas.at(0, game.groundY()));
  std::puts("PASS play frame, visible bird, pipe caps, empty gap, and floor");

  game.phase = flappy::Phase::GameOver;
  game.score = 12;
  game.best = 23;
  flappy::render(canvas, game);
  assert(canvas.at(18, 8));
  assert(canvas.at(31, 20));
  assert(!canvas.at(33, 2));
  assert(!canvas.at(0, 4));
  assert(!canvas.at(71, 36));
  int panelPixels = 0;
  for (int y = 9; y < 31; ++y)
    for (int x = 12; x < 60; ++x)
      if (canvas.at(x, y)) ++panelPixels;
  assert(panelPixels > 50);
  game.gameOverPage = 1;
  flappy::render(canvas, game);
  game.gameOverPage = 2;
  flappy::render(canvas, game);
  std::puts("PASS 8x8 score screen and metric pages");

  game.score = 65535;
  game.best = 65535;
  for (int mode = 0; mode < 3; ++mode) {
    game.phase = static_cast<flappy::Phase>(mode);
    for (int offset = -20; offset < 100; ++offset) {
      game.pipes[0].xQ = offset * flappy::Scale;
      game.pipes[1].xQ = (offset + flappy::PipeSpacing) * flappy::Scale;
      game.birdYQ = (offset - 10) * flappy::Scale;
      game.pipes[0].gapTop = 3 + ((offset + 20) % 16);
      game.pipes[1].gapTop = 18 - ((offset + 20) % 16);
      flappy::render(canvas, game);
    }
  }
  std::puts("PASS all views, max scores, and off-screen clipping under sanitizers");
}
