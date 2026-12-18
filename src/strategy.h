#ifndef STRATEGY_H
#define STRATEGY_H

#include "game.h"

extern int simulation(const Game *game);
extern int simulationWithResult(const Game *game, int remaining[PLAYER_NUM]);

#endif