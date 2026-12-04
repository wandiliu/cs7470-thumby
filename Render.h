#ifndef THUMBY_FLAPPY_RENDER_H
#define THUMBY_FLAPPY_RENDER_H

#include "Canvas.h"
#include "Game.h"
#include <stdio.h>

namespace flappy {

inline void centerText(Canvas& c, int y, const char* text, int scale = 1) {
  c.text((Width - Canvas::textWidth(text, scale)) / 2, y, text, scale);
}

inline void centerText8(Canvas& c, int y, const char* text) {
  c.text8((Width - static_cast<int>(strlen(text)) * 8) / 2, y, text);
}

inline const char* modeLabel(Mode mode) {
  if (mode == Mode::Classic) return "CLASSIC";
  return mode == Mode::Improved ? "IMPROVED" : "VERTICAL";
}

template <typename Display>
inline void drawBird(Display& c, int x, int y, uint32_t ticks) {
  const uint8_t shape[5] = {28, 62, 59, 62, 28};
  for (int row = 0; row < BirdH; ++row)
    for (int col = 0; col < BirdW; ++col)
      if (shape[row] & (1u << (5 - col))) c.pixel(x + col, y + row);
  c.pixel(x + 4, y + 1, false); // Eye.
  c.rect(x + 1, y + (((ticks / 4) % 2) ? 2 : 3), 2, 1, true, false);
}

inline void drawPipe(Canvas& c, int x, int gapTop, int gapHeight, int groundY) {
  const int bottom = gapTop + gapHeight;
  c.rect(x + 1, 0, PipeW - 2, gapTop);
  c.rect(x, gapTop - 3, PipeW, 3, true);
  c.rect(x + 1, gapTop - 2, PipeW - 2, 1, true, false);
  c.rect(x + 1, bottom, PipeW - 2, groundY - bottom);
  c.rect(x, bottom, PipeW, 3, true);
  c.rect(x + 1, bottom + 1, PipeW - 2, 1, true, false);
}

inline void drawGround(Canvas& c, uint32_t ticks, int groundY) {
  c.rect(0, groundY, Width, 1, true);
  for (int x = 0; x < Width; ++x)
    if (((x + static_cast<int>((ticks / 2) % 4)) % 4) < 2)
      c.pixel(x, Height - 1);
}

inline void drawGameOverGround(Canvas& c, uint32_t ticks) {
  for (int x = 0; x < Width; ++x)
    if (((x + static_cast<int>((ticks / 2) % 4)) % 4) < 2)
      c.pixel(x, Height - 1);
}

inline void dimGameOverBackground(Canvas& c) {
  // The monochrome display cannot lower brightness per pixel, so remove every
  // other background pixel. Foreground text is drawn afterward at full contrast.
  for (int y = 0; y < Height; ++y)
    for (int x = 0; x < Width; ++x)
      if (((x + y) & 1) == 0) c.pixel(x, y, false);
}

inline void drawStartPrompt(Canvas& c) {
  const int pressWidth = Canvas::textWidth("PRESS");
  const int startWidth = Canvas::textWidth("TO START");
  const int totalWidth = pressWidth + 3 + 5 + 3 + startWidth;
  const int x = (Width - totalWidth) / 2;
  c.text(x, 29, "PRESS");
  const int circleX = x + pressWidth + 3;
  c.rect(circleX + 1, 29, 3, 1, true);
  c.rect(circleX, 30, 5, 3, true);
  c.rect(circleX + 1, 33, 3, 1, true);
  c.text(circleX + 8, 29, "TO START");
}

// Maps a 40x72 logical game view onto the 72x40 physical screen. When the
// Thumby is turned counterclockwise, this appears as an upright tall display.
class RotatedCanvas {
public:
  explicit RotatedCanvas(Canvas& target) : target_(target) {}
  void clear() { target_.clear(); }
  void pixel(int x, int y, bool on = true) {
    if (x < 0 || x >= VerticalWidth || y < 0 || y >= VerticalHeight) return;
    target_.pixel(VerticalHeight - 1 - y, x, on);
  }
  void rect(int x, int y, int w, int h, bool fill = false, bool on = true) {
    for (int dy = 0; dy < h; ++dy)
      for (int dx = 0; dx < w; ++dx)
        if (fill || dy == 0 || dy == h - 1 || dx == 0 || dx == w - 1)
          pixel(x + dx, y + dy, on);
  }
  void text(int x, int y, const char* s, int scale = 1) {
    while (s && *s) {
      const uint16_t bits = Canvas::glyphFor(*s++);
      for (int row = 0; row < 5; ++row)
        for (int col = 0; col < 3; ++col)
          if (bits & (1u << (row * 3 + 2 - col)))
            rect(x + col * scale, y + row * scale, scale, scale, true);
      x += 4 * scale;
    }
  }
private:
  Canvas& target_;
};

inline void renderVertical(Canvas& physical, const Game& game) {
  RotatedCanvas c(physical);
  c.clear();
  if (game.phase != Phase::GameOver) {
    for (int i = 0; i < 2; ++i) {
      const int x = game.pipeX(i), bottom = game.pipes[i].gapTop + game.gapHeight();
      c.rect(x + 1, 0, PipeW - 2, game.pipes[i].gapTop);
      c.rect(x, game.pipes[i].gapTop - 3, PipeW, 3, true);
      c.rect(x + 1, bottom, PipeW - 2, game.groundY() - bottom);
      c.rect(x, bottom, PipeW, 3, true);
    }
    drawBird(c, game.birdX(), game.birdY(), game.ticks);
  }
  c.rect(0, game.groundY(), VerticalWidth, 1, true);
  if (game.phase == Phase::Playing) {
    char score[6];
    snprintf(score, sizeof(score), "%u", static_cast<unsigned>(game.score));
    c.text(1, 1, score, 2);
  } else if (game.phase == Phase::GameOver) {
    char score[6];
    if (game.gameOverPage == 0) {
      snprintf(score, sizeof(score), "%u", static_cast<unsigned>(game.score));
      c.text(5, 25, "SCORE");
      c.text(8, 36, score, 2);
    } else if (game.gameOverPage == 1) {
      snprintf(score, sizeof(score), "%u", static_cast<unsigned>(game.best));
      c.text(3, 25, "BEST");
      c.text(8, 36, score, 2);
    } else {
      c.text(1, 30, "<");
      c.text(5, 30, modeLabel(game.mode));
      c.text(36, 30, ">");
    }
    c.text(3, 56, "UP/DN");
  }
}

inline void render(Canvas& c, const Game& game) {
  c.clear();
  if (game.phase == Phase::Title) {
    centerText(c, 1, "FLAPPY", 2);
    const char* modeName = modeLabel(game.mode);
    const int modeWidth = Canvas::textWidth(modeName);
    const int modeX = (Width - modeWidth) / 2;
    c.text(modeX - 8, 19, "<");
    c.text(modeX, 19, modeName);
    c.text(modeX + modeWidth + 4, 19, ">");
    drawStartPrompt(c);
  } else if (game.phase != Phase::GameOver ||
             (game.mode == Mode::Classic && game.gameOverPage != 2)) {
    for (int i = 0; i < 2; ++i)
      drawPipe(c, game.pipeX(i), game.pipes[i].gapTop, game.gapHeight(), game.groundY());
    drawBird(c, BirdX, game.birdY(), game.ticks);
    if (game.phase == Phase::Playing) {
      char score[6];
      snprintf(score, sizeof(score), "%u", static_cast<unsigned>(game.score));
      if (game.mode == Mode::Classic) {
        const int width = Canvas::textWidth(score);
        c.rect((Width - width) / 2 - 1, 1, width + 2, 7, true, false);
        centerText(c, 2, score);
      } else {
        const int hudWidth = Canvas::textWidth(score, 2);
        c.rect(0, 0, hudWidth + 4, 12, true, false);
        c.text(2, 1, score, 2);
      }
    }
  }
  if (game.phase == Phase::GameOver &&
      !(game.mode == Mode::Classic && game.gameOverPage != 2))
    drawGameOverGround(c, game.ticks);
  else
    drawGround(c, game.ticks, game.groundY());
  if (game.phase == Phase::GameOver) {
    char line[20];
    if (game.mode == Mode::Classic && game.gameOverPage != 2) {
      c.rect(6, 5, 60, 30, true, false);
      c.rect(6, 5, 60, 30);
      centerText(c, 9, "GAME OVER");
      snprintf(line, sizeof(line), "SCORE %u", static_cast<unsigned>(game.score));
      centerText(c, 16, line);
      snprintf(line, sizeof(line), "BEST %u", static_cast<unsigned>(game.best));
      centerText(c, 22, line);
      centerText(c, 28, "A/B RETRY");
    } else if (game.gameOverPage == 0) {
      dimGameOverBackground(c);
      drawGameOverGround(c, game.ticks);
      centerText8(c, 8, "SCORE");
      snprintf(line, sizeof(line), "%u", static_cast<unsigned>(game.score));
      centerText8(c, 20, line);
      centerText(c, 31, "UP/DN MORE");
    } else if (game.gameOverPage == 1) {
      dimGameOverBackground(c);
      drawGameOverGround(c, game.ticks);
      centerText8(c, 8, "HI SCORE");
      snprintf(line, sizeof(line), "%u", static_cast<unsigned>(game.best));
      centerText8(c, 20, line);
      centerText(c, 31, "UP/DN MORE");
    } else {
      dimGameOverBackground(c);
      drawGameOverGround(c, game.ticks);
      c.text(0, 22, "<");
      centerText8(c, 19, modeLabel(game.mode));
      c.text(68, 22, ">");
      centerText(c, 31, "L/R SWITCH");
    }
  }
}

} // namespace flappy
#endif
