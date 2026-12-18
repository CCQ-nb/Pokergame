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
//Game is the single source of truth for the whole game.
void gamePlay(Game *game) {
    int i;
    Comb combNext;
    Player *refs[PLAYER_NUM];

    if (game == NULL) {
        return;
    }

    if (game->playerNum <= 0 || game->playerNum > PLAYER_NUM) {
        return;
    }

    for (i = 0; i < game->playerNum; i ++) {
        refs[i] = &game->playersRecord[i];
    }

    printf("\n\nPlay the game:\n");

    while (!game->isEnd) {

        //Game just start.
        //Or no one play comb.New turn
        if (game->prePlayPlayer == game->curPlayer) {

            game->combCur = playFirst(refs[game->curPlayer], COMB_NUM);
            displayPlay(refs, game->curPlayer, game->combCur, PLAYER_CARD_NUM);

            game->prePlayPlayer = game->curPlayer;
        }
        else {
            combNext = playSecond(refs[game->curPlayer], game->combCur);

            //give up
            if (combNext.maxFace == 0) {
                displayPlay(refs, game->curPlayer, combNext, PLAYER_CARD_NUM);
            }
            else {
                displayPlay(refs, game->curPlayer, combNext, PLAYER_CARD_NUM);
                game->combCur = combNext;

                game->prePlayPlayer = game->curPlayer;
            }
        }

        if (isWin(refs[game->curPlayer], PLAYER_CARD_NUM)) {
            game->winner = game->curPlayer;
            game->isEnd = true;
            printf("\n");
            break;
        }

        game->curPlayer ++;

        //Reset the curPlayer
        if (game->curPlayer == game->playerNum) {
            game->curPlayer = 0;
        }
    }

    displayGameResult(refs, game->playerNum, PLAYER_CARD_NUM);
}
