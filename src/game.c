#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "player.h"
#include "deck_maneger.h"
#include "game.h"

extern char showFace(int face);

//Judge if player win
bool isWin(Player *player, int playerCardNum) {

    int i;
    bool win = true;

    for (i = 0; i < playerCardNum; i ++) {
        if (!(player->deckPlayer[i].isPlay)) {
            win = false;
        }
    }

    return win;
}

//Display one play (or give up).
//The cards of comb have already been marked isPlay, so the count before
//this play is (unplayed cards now + comb.cardNum).
void displayPlay(Player *players[], int playerSeq, Comb comb, int playerCardNum) {
    int i;
    int cardSeq;
    int face;
    int suit;
    int remaining = 0;
    char show;

    for (i = 0; i < playerCardNum; i ++) {
        if (!players[playerSeq]->deckPlayer[i].isPlay) {
            remaining ++;
        }
    }

    remaining += comb.cardNum;

    printf("  Player_%c (%2d): ", (char)('A' + playerSeq), remaining);

    if (comb.combId == 0 || comb.cardNum == 0) {
        printf("give up\n");
        return;
    }

    printf("play [ ");

    for (i = 0; i < comb.cardNum; i ++) {

        cardSeq = comb.seqInDeck[i];
        face = players[playerSeq]->deckPlayer[cardSeq].face;
        suit = players[playerSeq]->deckPlayer[cardSeq].suit;

        if (face == 10) {
            printf("10.%d", suit);
        }
        else {
            show = showFace(face);
            printf("%c.%d", show, suit);
        }

        if (i < comb.cardNum - 1) {
            printf(", ");
        }
    }

    printf("]\n");
}

//Display game results
void displayGameResult(Player *players[], int playerNum, int playerCardNum) {
    int i;
    int j;
    int winner = -1;
    int remaining;

    printf("Game results:\n");

    for (i = 0; i < playerNum; i ++) {
        if (isWin(players[i], playerCardNum)) {
            winner = i;
            break;
        }
    }

    if (winner == -1) {
        printf("  No winner.\n");
        return;
    }

    //All other players' remaining cards, then the winner.
    for (i = 0; i < playerNum; i ++) {
        if (i == winner) {
            continue;
        }

        remaining = 0;

        for (j = 0; j < playerCardNum; j ++) {
            if (!players[i]->deckPlayer[j].isPlay) {
                remaining ++;
            }
        }

        printf("  Player_%c remains %d cards.\n", (char)('A' + i), remaining);
    }

    printf("  Player_%c is the winner.\n", (char)('A' + winner));
}

//Manage games
//Current Features: One player always plays first and another play second.(Two players)
void gamePlay(Player *players[]) {
    int prePlayPlayer = 0;      //Player who play comb previously
    int curPlayer = 0;          //0->A 1->B ...(A start Now)
    Comb combCur;
    Comb combNext;

    memset(&combCur, 0, sizeof(combCur));

    printf("\n\nPlay the game:\n");

    while (1) {

        //Game just start.
        //Or no one play comb.New turn
        if (prePlayPlayer == curPlayer) {

            combCur = playFirst(players[curPlayer], COMB_NUM);
            displayPlay(players, curPlayer, combCur, PLAYER_CARD_NUM);

            prePlayPlayer = curPlayer;
        }
        else {
            combNext = playSecond(players[curPlayer], combCur);

            //give up
            if (combNext.maxFace == 0) {
                displayPlay(players, curPlayer, combNext, PLAYER_CARD_NUM);
            }
            else {
                displayPlay(players, curPlayer, combNext, PLAYER_CARD_NUM);
                combCur = combNext;

                prePlayPlayer = curPlayer;
            }
        }

        if (isWin(players[curPlayer], PLAYER_CARD_NUM)) {
            printf("\n");
            break;
        }

        curPlayer ++;

        //Reset the curPlayer
        if (curPlayer == PLAYER_NUM) {
            curPlayer = 0;
        }
    }

    displayGameResult(players, PLAYER_NUM, PLAYER_CARD_NUM);
}
