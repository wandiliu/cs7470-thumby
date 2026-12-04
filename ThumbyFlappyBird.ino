// Needs the Arduino-Pico 2.2.1 board package; see README for board settings.

#include <Thumby.h>
#include "Game.h"
#include "Render.h"

Thumby thumby;
flappy::Game game;
flappy::Canvas canvas;

static const uint32_t FrameMs = 33;
static uint32_t lastFrameMs = 0;
static uint32_t toneStartMs = 0;
static uint32_t toneLengthMs = 0;
static bool toneActive = false;
static bool previousButton = false;
static bool previousHorizontalButton = false;
static bool previousVerticalButton = false;
static const unsigned GameOverToneHz = 2000;
static const uint16_t LoudToneDuty = 32768;

static void drawFrame() {
  if (game.mode == flappy::Mode::Vertical && game.phase != flappy::Phase::Title)
    flappy::renderVertical(canvas, game);
  else
    flappy::render(canvas, game);
  thumby.writeBuffer(canvas.data, sizeof(canvas.data));
}

static void startTone(unsigned frequency, uint32_t length, uint32_t now) {
  // Keep frequencies >= 2 kHz: the old library has a 16-bit PWM wrap limit.
  // 50% PWM duty is the piezo's loudest setting on Thumby hardware.
  thumby.play(frequency, LoudToneDuty);
  toneStartMs = now;
  toneLengthMs = length;
  toneActive = true;
}

void setup() {
  thumby.begin();
  thumby.stopPlay();
  game = flappy::Game(micros() ^ 0xa5a5f00du);
  lastFrameMs = millis();
  drawFrame();
}

void loop() {
  const uint32_t now = millis();
  if (toneActive && now - toneStartMs >= toneLengthMs) {
    thumby.stopPlay();
    toneActive = false;
  }
  if (now - lastFrameMs < FrameMs) {
    delay(1);
    return;
  }
  lastFrameMs += FrameMs;
  if (now - lastFrameMs > FrameMs * 4) lastFrameMs = now;

  const bool horizontalButton = thumby.isPressed(BUTTON_L | BUTTON_R);
  const bool horizontalPressed = horizontalButton && !previousHorizontalButton;
  previousHorizontalButton = horizontalButton;
  if ((game.phase == flappy::Phase::Title ||
       (game.phase == flappy::Phase::GameOver && game.gameOverPage == 2)) && horizontalPressed) {
    game.cycleMode(thumby.isPressed(BUTTON_L) ? -1 : 1);
  }
  const bool verticalButton = thumby.isPressed(BUTTON_U | BUTTON_D);
  const bool verticalPressed = verticalButton && !previousVerticalButton;
  previousVerticalButton = verticalButton;
  if (game.phase == flappy::Phase::GameOver && verticalPressed)
    game.changeGameOverPage(thumby.isPressed(BUTTON_U) ? -1 : 1);

  // Classic uses the original A/B controls. Improved and Vertical modes accept
  // the D-pad while playing. Up/down browse game-over metrics; A/B retry.
  const bool actionButtons = thumby.isPressed(BUTTON_A | BUTTON_B);
  const bool dpadButtons = thumby.isPressed(BUTTON_L | BUTTON_R | BUTTON_U | BUTTON_D);
  const bool button = actionButtons ||
      (game.phase == flappy::Phase::Playing && game.mode != flappy::Mode::Classic && dpadButtons);
  const bool pressed = button && !previousButton;
  previousButton = button;
  const flappy::Phase before = game.phase;
  const uint16_t oldScore = game.score;
  game.step(button);

  if (before == flappy::Phase::Playing && game.phase == flappy::Phase::GameOver)
    startTone(GameOverToneHz, 350, now);
  else if (game.score > oldScore)
    startTone(5000, 40, now);
  else if (pressed && game.phase == flappy::Phase::Playing)
    startTone(3000, 20, now);

  drawFrame();
}
