#ifndef PLAYER_H
#define PLAYER_H

#include <stdio.h>
#include "deck_maneger.h"

#define PLAYER_CARD_NUM 24
#define PLAYER_NUM 2


typedef struct Card Card;

typedef enum {
    ONE = 1,
    TWO,
    THREE,
    STRAIGHT,
    BOMB
} combId;

typedef struct Comb {
    int combId;
    int maxFace;
    int cardNum;
    int seqInDeck[PLAYER_CARD_NUM];
} Comb;

typedef struct Player{
    Card deckPlayer[PLAYER_CARD_NUM];
    Card deckPlan[PLAYER_CARD_NUM][PLAYER_CARD_NUM];
    Comb combPlan[PLAYER_CARD_NUM];         //use countPlan to show number
    int countFace[PLAYER_CARD_NUM];
    int countSeq1[PLAYER_CARD_NUM];
    int countCount[PLAYER_CARD_NUM];
    int countPlan;
    int top;
} Player;

extern Player *players[PLAYER_NUM];
extern void createPlayers(int playerNum);
extern void displayPlayers(Player *players[], int playerNum, int playerCardNum);
extern void sortPlayerDeck(Player *players[], int playerNum, int playerCardNum);
extern void countPlayerCard(Player *players[], int playerNum, int playerCardNum);
extern void displayPlanDeck(Player *players[], int playerNum);
extern void cardPlan(Player *player, int playerCardNum, int cardFaceRange);
extern void displayComb(Player *players[], int playerNum);
extern int findSeqInDeck(Player *player, int face, int cardFaceRange);
extern Comb findStraight(Player *player, int cardFaceRange);

#endif