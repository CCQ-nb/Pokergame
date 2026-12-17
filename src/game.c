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
void displayPlay(Player *players[], int playerSeq, Comb comb) {
    int i;
    int cardSeq;
    int face;
    int suit;
    char show;

    printf("  Player_%c: ", (char)('A' + playerSeq));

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
void displayGameResult(Player *players[]) {
    int i;
    int winner;
    int loser;
    int remaining = 0;

    if (isWin(players[0], PLAYER_CARD_NUM)) {
        winner = 0;
    }
    else if (isWin(players[1], PLAYER_CARD_NUM)) {
        winner = 1;
    }
    else {
        printf("  No winner.\n");
        return;
    }

    loser = 1 - winner;

    for (i = 0; i < PLAYER_CARD_NUM; i ++) {
        if (!players[loser]->deckPlayer[i].isPlay) {
            remaining ++;
        }
    }

    printf("Game results:\n");
    printf("  Player_%c is the winner.\n", (char)('A' + winner));
    printf("  Player_%c remains %d cards.\n", (char)('A' + loser), remaining);
}

//Manage games
//Current Features: One player always plays first and another play second.(Two players)
void gamePlay(Player *players[]) {
    Comb combPre;
    Comb combSecond;

    printf("\n\nPlay the game:\n");

    while (!(isWin(players[0], PLAYER_CARD_NUM) || isWin(players[1], PLAYER_CARD_NUM))) {

        combPre = playFirst(players[0], COMB_NUM);
        displayPlay(players, 0, combPre);

        if (isWin(players[0], PLAYER_CARD_NUM)) {
            printf("\n");
            break;
        }

        combSecond = playSecond(players[1], combPre);
        displayPlay(players, 1, combSecond);

        printf("\n");
    }

    displayGameResult(players);
}
