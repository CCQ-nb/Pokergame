#ifndef GAME_H
#define GAME_H

#include <stdbool.h>
#include "player.h"
#include "deck_maneger.h"

//Record real-time information
typedef struct {
    Player playersRecord[PLAYER_NUM];
    Comb combCur;
    int prePlayPlayer;
    int curPlayer;
    int winner;         //No Winner->(-1)
    int playerNum;
    bool isEnd;
} Game;

extern void gamePlay(Game *game);
extern bool isWin(Player *player, int playerCardNum);
extern char showFace(int face);
extern void displayPlay(Player *players[], int playerSeq, Comb comb, int playerCardNum);
extern void displayGameResult(Player *players[], int playerNum, int playerCardNum);
extern void gameStateRecord(Game *game, Player *players[], Comb combCur, int prePlayPlayer, int curPlayer, int isEnd, int winner, int playerNum);

#endif