#include "../Game.h"
#include <cstdio>
#include <cstdlib>

static unsigned checks = 0;
#define CHECK(condition) do { ++checks; if (!(condition)) { \
    std::fprintf(stderr, "%s:%d: CHECK(%s) failed\n", __FILE__, __LINE__, #condition); \
    std::exit(1); } } while (0)

static void title_is_idle() {
    flappy::Game game;
    CHECK(game.phase == flappy::Phase::Title);
    CHECK(game.score == 0 && game.best == 0 && game.ticks == 0);
    CHECK(game.pipeX(0) == flappy::Width && game.pipeX(1) == flappy::Width + game.pipeSpacing());
    CHECK(game.birdY() >= 0 && game.birdY() + flappy::BirdH <= flappy::GroundY);
    const int y = game.birdYQ;
    for (int i = 0; i < 100; ++i) game.step(false);
    CHECK(game.phase == flappy::Phase::Title);
    CHECK(game.birdYQ == y && game.velocityQ == 0);
    CHECK(game.pipeX(0) == flappy::Width && game.pipeX(1) == flappy::Width + game.pipeSpacing());
}

static void input_edges_control_flight() {
    flappy::Game game;
    game.step(true);
    CHECK(game.phase == flappy::Phase::Playing);
    CHECK(game.velocityQ == -300);
    const int y = game.birdYQ;
    game.step(true);
    CHECK(game.velocityQ == -276);
    CHECK(game.birdYQ == y - 276);
    CHECK(game.pipes[0].xQ == 72 * flappy::Scale - 128);
    game.step(true);
    CHECK(game.velocityQ == -252);
    game.step(false);
    CHECK(game.velocityQ == -228);
    game.step(true);
    CHECK(game.velocityQ == -276);
    game.step(true);
    CHECK(game.velocityQ == -252);
}

static void title_mode_selection_sets_the_matching_pipe_spacing() {
    flappy::Game game;
    CHECK(game.mode == flappy::Mode::Classic);
    CHECK(game.pipeSpacing() == flappy::ClassicPipeSpacing);
    CHECK(game.pipeX(1) - game.pipeX(0) == flappy::ClassicPipeSpacing);
    game.selectMode(flappy::Mode::Improved);
    CHECK(game.mode == flappy::Mode::Improved);
    CHECK(game.pipeSpacing() == flappy::ImprovedPipeSpacing);
    game.step(true);
    game.selectMode(flappy::Mode::Improved);
    CHECK(game.mode == flappy::Mode::Improved);

    game.phase = flappy::Phase::GameOver;
    game.changeGameOverPage(1);
    CHECK(game.gameOverPage == 1);
    game.changeGameOverPage(1);
    CHECK(game.gameOverPage == 2);
    game.changeGameOverPage(1);
    CHECK(game.gameOverPage == 0);
    game.changeGameOverPage(-1);
    CHECK(game.gameOverPage == 2);
}

static void collisions_use_bounding_boxes() {
    struct Case { int yQ; int pipeXQ; bool dead; };
    const Case cases[] = {
        {-1, 72 * 256, true}, {32 * 256 + 1, 72 * 256, true},
        {0, 72 * 256, false}, {32 * 256, 72 * 256, false},
        {9 * 256, 14 * 256 + 128, true},
        {22 * 256, 14 * 256 + 128, true},
        {10 * 256, 14 * 256 + 128, false},
        {21 * 256, 14 * 256 + 128, false},
        {8 * 256, 20 * 256 + 128, false},
        {8 * 256, 20 * 256 + 127, true},
        {8 * 256, 5 * 256 + 128, false}
    };
    for (const Case& c : cases) {
        flappy::Game game;
        game.phase = flappy::Phase::Playing;
        game.birdYQ = c.yQ;
        game.velocityQ = -24;
        game.pipes[0].xQ = c.pipeXQ;
        game.pipes[0].gapTop = 10;
        game.score = 7;
        game.step(false);
        CHECK((game.phase == flappy::Phase::GameOver) == c.dead);
        if (c.dead) {
            CHECK(game.best == 7);
            const int y = game.birdYQ, x = game.pipes[0].xQ;
            game.step(false);
            CHECK(game.birdYQ == y && game.pipes[0].xQ == x);
        }
    }
    flappy::Game falling;
    falling.step(true);
    for (int i = 0; i < 100 && falling.phase == flappy::Phase::Playing; ++i)
        falling.step(false);
    CHECK(falling.phase == flappy::Phase::GameOver);
    CHECK(falling.birdYQ + flappy::BirdH * flappy::Scale > flappy::GroundY * flappy::Scale);
}

static void scoring_is_once_only_and_saturates() {
    flappy::Game game;
    game.phase = flappy::Phase::Playing;
    game.birdYQ = 16 * 256;
    game.velocityQ = -24;
    game.pipes[0].xQ = 5 * 256 + 129;
    game.pipes[0].gapTop = 10;
    game.step(false);
    CHECK(game.score == 0);
    game.velocityQ = -24;
    game.step(false);
    CHECK(game.score == 1 && game.pipes[0].scored);
    for (int i = 0; i < 3; ++i) { game.velocityQ = -24; game.step(false); }
    CHECK(game.score == 1);
    game.score = 65535;
    game.pipes[0].scored = false;
    game.velocityQ = -24;
    game.step(false);
    CHECK(game.score == 65535 && game.pipes[0].scored);
    flappy::Game dying;
    dying.phase = flappy::Phase::Playing;
    dying.birdYQ = -1;
    dying.velocityQ = -24;
    dying.pipes[0].xQ = 5 * 256 + 128;
    dying.step(false);
    CHECK(dying.phase == flappy::Phase::GameOver && dying.score == 0);
}

static void pipes_recycle_with_spacing_and_seeded_gaps() {
    flappy::Game game;
    game.phase = flappy::Phase::Playing;
    game.birdYQ = 16 * 256;
    game.velocityQ = -24;
    game.pipes[0].xQ = -9 * 256 + 128;
    game.pipes[0].scored = true;
    game.pipes[1].xQ = 33 * 256 + 128;
    game.step(false);
    CHECK(game.pipes[0].xQ == -9 * 256 && game.pipes[0].scored);
    game.velocityQ = -24;
    game.step(false);
    CHECK(game.pipes[0].xQ == game.pipes[1].xQ + game.pipeSpacing() * 256);
    CHECK(!game.pipes[0].scored);
    const uint32_t seeds[] = {0, 1, 123, 0xffffffffu};
    for (uint32_t seed : seeds) {
        flappy::Game a(seed), b(seed);
        unsigned seenGaps = 0;
        for (int round = 0; round < 64; ++round) {
            for (int i = 0; i < 2; ++i) {
                CHECK(a.pipes[i].gapTop == b.pipes[i].gapTop);
                CHECK(a.pipes[i].gapTop >= 3 && a.pipes[i].gapTop <= 18);
                seenGaps |= 1u << static_cast<unsigned>(a.pipes[i].gapTop - 3);
            }
            const int recycled = round % 2;
            a.phase = b.phase = flappy::Phase::Playing;
            a.birdYQ = b.birdYQ = 16 * 256;
            a.velocityQ = b.velocityQ = -24;
            a.pipes[recycled].xQ = b.pipes[recycled].xQ = -10 * 256;
            a.pipes[1 - recycled].xQ = b.pipes[1 - recycled].xQ = 32 * 256;
            a.pipes[recycled].scored = b.pipes[recycled].scored = true;
            a.step(false); b.step(false);
            CHECK(a.pipes[recycled].xQ == a.pipes[1 - recycled].xQ + a.pipeSpacing() * 256);
            CHECK(!a.pipes[recycled].scored && !b.pipes[recycled].scored);
        }
        CHECK((seenGaps & (seenGaps - 1u)) != 0);
    }
    flappy::Game one(1), two(2);
    CHECK(one.pipes[0].gapTop != two.pipes[0].gapTop ||
          one.pipes[1].gapTop != two.pipes[1].gapTop);
}

static void restart_requires_guard_and_fresh_press() {
    flappy::Game game;
    game.step(true);
    game.score = 7;
    game.birdYQ = 33 * 256;
    game.velocityQ = 0;
    game.step(true);
    CHECK(game.phase == flappy::Phase::GameOver && game.best == 7);
    for (int i = 0; i < 30; ++i) game.step(true);
    CHECK(game.phase == flappy::Phase::GameOver);
    game.step(false);
    game.step(true);
    CHECK(game.phase == flappy::Phase::Playing);
    CHECK(game.score == 0 && game.best == 7 && game.ticks == 0);
    CHECK(game.birdYQ == 16 * 256 && game.velocityQ == -300);
    CHECK(game.pipeX(0) == flappy::Width && game.pipeX(1) == flappy::Width + game.pipeSpacing());
    CHECK(!game.pipes[0].scored && !game.pipes[1].scored);
    game.step(true);
    CHECK(game.velocityQ == -276);
    game.score = 2;
    game.birdYQ = -500;
    game.velocityQ = -24;
    game.step(false);
    CHECK(game.phase == flappy::Phase::GameOver && game.best == 7);
    for (int i = 0; i < 13; ++i) game.step(false);
    game.step(true); // Tick 14: too early, and this press must not be queued.
    CHECK(game.phase == flappy::Phase::GameOver);
    game.step(true); // Tick 15: still held, not a fresh edge.
    CHECK(game.phase == flappy::Phase::GameOver);
    game.step(false);
    game.step(true);
    CHECK(game.phase == flappy::Phase::Playing && game.best == 7);

    flappy::Game boundary;
    boundary.phase = flappy::Phase::Playing;
    boundary.birdYQ = -1;
    boundary.velocityQ = -24;
    boundary.step(false);
    for (int i = 0; i < 14; ++i) boundary.step(false);
    boundary.step(true); // A new press on tick 15 is accepted.
    CHECK(boundary.phase == flappy::Phase::Playing);
}

int main() {
    title_is_idle();
    input_edges_control_flight();
    title_mode_selection_sets_the_matching_pipe_spacing();
    collisions_use_bounding_boxes();
    scoring_is_once_only_and_saturates();
    pipes_recycle_with_spacing_and_seeded_gaps();
    restart_requires_guard_and_fresh_press();
    std::printf("PASS: %u checks\n", checks);
}
