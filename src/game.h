#ifndef GAME_H
#define GAME_H

#include "player.h"
#include "deck_maneger.h"

extern void gamePlay(Player *players[]);
extern bool isWin(Player *player, int playerCardNum);
extern void displayPlay(Player *players[], int playerSeq, Comb comb, int playerCardNum);
extern void displayGameResult(Player *players[], int playerNum, int playerCardNum);

#endif