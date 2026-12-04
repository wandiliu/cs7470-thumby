#ifndef THUMBY_FLAPPY_GAME_H
#define THUMBY_FLAPPY_GAME_H

#include <stdint.h>

namespace flappy {
constexpr int Width = 72;
constexpr int Height = 40;
constexpr int VerticalWidth = 40;
constexpr int VerticalHeight = 72;
constexpr int ClassicGroundY = 37;
constexpr int ImprovedGroundY = 38;
constexpr int VerticalGroundY = 70;
constexpr int GroundY = ImprovedGroundY;
constexpr int BirdX = 14;
constexpr int BirdW = 6;
constexpr int BirdH = 5;
constexpr int PipeW = 9;
constexpr int ClassicGapH = 16;
constexpr int ImprovedGapH = 24;
constexpr int VerticalGapH = 28;
constexpr int GapH = ClassicGapH;
constexpr int ClassicPipeSpacing = 42;
// A wider interval gives the player more time to recover after clearing a pipe.
constexpr int ImprovedPipeSpacing = 42;
constexpr int PipeSpacing = ImprovedPipeSpacing;
constexpr int Scale = 256;
constexpr uint8_t RestartDelayTicks = 15;

enum class Phase { Title, Playing, GameOver };
enum class Mode { Classic, Improved, Vertical };
struct Pipe { int xQ; int gapTop; bool scored; };

struct Game {
    Phase phase;
    int birdYQ;
    int velocityQ;
    Pipe pipes[2];
    uint16_t score, best;
    uint32_t ticks;
    Mode mode;
    uint8_t gameOverPage;

    explicit Game(uint32_t seed = 1)
        : phase(Phase::Title), birdYQ(16 * Scale), velocityQ(0),
          pipes{{Width * Scale, 8, false}, {(Width + ClassicPipeSpacing) * Scale, 8, false}},
          score(0), best(0), ticks(0), mode(Mode::Classic), gameOverPage(0),
          rng_(seed ? seed : 1) {
        pipes[0].gapTop = nextGap();
        pipes[1].gapTop = nextGap();
    }

    void step(bool buttonDown) {
        const bool pressed = buttonDown && !buttonWasDown_;
        buttonWasDown_ = buttonDown;
        ++ticks;
        if (phase == Phase::Title) {
            if (pressed) startRun();
            return;
        }
        if (phase == Phase::GameOver) {
            if (gameOverTicks_ < RestartDelayTicks) ++gameOverTicks_;
            if (gameOverTicks_ >= RestartDelayTicks && pressed) startRun();
            return;
        }
        if (pressed) velocityQ = -300;
        velocityQ += 24;
        birdYQ += velocityQ;
        for (int i = 0; i < 2; ++i) pipes[i].xQ -= 128;
        bool collision = birdYQ < 0 || birdYQ + BirdH * Scale > groundY() * Scale;
        for (int i = 0; i < 2; ++i) {
            const Pipe& p = pipes[i];
            const bool overlap = p.xQ < (birdX() + BirdW) * Scale &&
                                 p.xQ + PipeW * Scale > birdX() * Scale;
            if (overlap && (birdYQ < p.gapTop * Scale ||
                            birdYQ + BirdH * Scale > (p.gapTop + gapHeight()) * Scale))
                collision = true;
        }
        if (collision) {
            phase = Phase::GameOver;
            gameOverTicks_ = 0;
            gameOverPage = 0;
            if (score > best) best = score;
            return;
        }
        for (int i = 0; i < 2; ++i) {
            Pipe& p = pipes[i];
            if (!p.scored && p.xQ + PipeW * Scale <= birdX() * Scale) {
                p.scored = true;
                if (score < 65535u) ++score;
            }
            if (p.xQ + PipeW * Scale < 0) {
                p.xQ = pipes[1 - i].xQ + pipeSpacing() * Scale;
                p.gapTop = nextGap();
                p.scored = false;
            }
        }
    }
    int birdY() const { return birdYQ / Scale; }
    int pipeX(int index) const { return pipes[index].xQ / Scale; }
    int pipeSpacing() const {
        return mode == Mode::Classic ? ClassicPipeSpacing : ImprovedPipeSpacing;
    }
    int groundY() const {
        if (mode == Mode::Classic) return ClassicGroundY;
        return mode == Mode::Improved ? ImprovedGroundY : VerticalGroundY;
    }
    int gapHeight() const {
        if (mode == Mode::Classic) return ClassicGapH;
        return mode == Mode::Improved ? ImprovedGapH : VerticalGapH;
    }
    int gameWidth() const { return mode == Mode::Vertical ? VerticalWidth : Width; }
    int gameHeight() const { return mode == Mode::Vertical ? VerticalHeight : Height; }
    int birdX() const { return mode == Mode::Vertical ? 8 : BirdX; }
    void selectMode(Mode selectedMode) {
        if (phase != Phase::Title && phase != Phase::GameOver) return;
        mode = selectedMode;
        for (int i = 0; i < 2; ++i) {
            pipes[i].xQ = (gameWidth() + i * pipeSpacing()) * Scale;
            pipes[i].scored = false;
        }
    }
    void cycleMode(int direction) {
        if (phase != Phase::Title && phase != Phase::GameOver) return;
        int index = static_cast<int>(mode) + (direction > 0 ? 1 : -1);
        if (index < 0) index = 2;
        if (index > 2) index = 0;
        selectMode(static_cast<Mode>(index));
    }
    void changeGameOverPage(int direction) {
        if (phase != Phase::GameOver || direction == 0) return;
        if (direction > 0) gameOverPage = static_cast<uint8_t>((gameOverPage + 1) % 3);
        else gameOverPage = static_cast<uint8_t>((gameOverPage + 2) % 3);
    }

private:
    bool buttonWasDown_ = false;
    uint8_t gameOverTicks_ = 0;
    uint32_t rng_;

    void startRun() {
        phase = Phase::Playing;
        birdYQ = (gameHeight() / 2) * Scale;
        velocityQ = -300;
        score = 0;
        ticks = 0;
        gameOverTicks_ = 0;
        gameOverPage = 0;
        for (int i = 0; i < 2; ++i) {
            pipes[i].xQ = (gameWidth() + i * pipeSpacing()) * Scale;
            pipes[i].gapTop = nextGap();
            pipes[i].scored = false;
        }
    }

    int nextGap() {
        rng_ ^= rng_ << 13;
        rng_ ^= rng_ >> 17;
        rng_ ^= rng_ << 5;
        const int maxGapTop = groundY() - gapHeight() - 3;
        return 3 + static_cast<int>(rng_ % static_cast<uint32_t>(maxGapTop - 2));
    }
};
} // namespace flappy
#endif
