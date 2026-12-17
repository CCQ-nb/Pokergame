#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "deck_maneger.h"

extern void gamePlay(Player *players[]);
extern bool isWin(Player *player, int playerCardNum);
extern void displayPlay(Player *players[], int playerSeq, Comb comb);
extern void displayGameResult(Player *players[]);

#endif