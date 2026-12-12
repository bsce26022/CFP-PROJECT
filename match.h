#pragma once
#include "game.h"

// Burhan's functions
void startMatch(Game& game);
void prepareServe(Game& game);
void updateCountdown(Game& game, float dt);
void awardPoint(Game& game, Point scorer);
void drawScoreboard(const Game& game);
void drawCountdown(const Game& game);
void drawPauseScreen();
void updateResults(Game& game);
void drawResults(const Game& game);
