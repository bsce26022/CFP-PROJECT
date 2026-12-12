
#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#include "game.h"

void updatePaddles(Game& game, float dt);

point updateBall(Game& game, float dt);

void drawCourt(const Game& game);

#endif


