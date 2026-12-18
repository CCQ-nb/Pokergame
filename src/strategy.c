#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "player.h"
#include "deck_maneger.h"
#include "game.h"
#include "strategy.h"

//Run one game on copies. The original Game is saved.
int simulateGame(const Game *game, Player players[PLAYER_NUM]) {
    int i;
    int playerNum;
    int curPlayer;
    int prePlayPlayer;
    int winner = -1;

    Comb combCur;
    Comb combNext;

    if (game == NULL) {
        return -1;
    }

    playerNum = game->playerNum;

    if (playerNum <= 0 || playerNum > PLAYER_NUM) {
        return -1;
    }

    for (i = 0; i < playerNum; i ++) {
        players[i] = game->playersRecord[i];
    }

    //game already end
    if (game->isEnd) {
        return game->winner;
    }

    curPlayer = game->curPlayer;
    prePlayPlayer = game->prePlayPlayer;
    combCur = game->combCur;

    while (1) {

        if (prePlayPlayer == curPlayer) {

            combCur = playFirst(&players[curPlayer], COMB_NUM);
            prePlayPlayer = curPlayer;
        }
        else {

            combNext = playSecond(&players[curPlayer], combCur);

            if (combNext.maxFace != 0) {
                combCur = combNext;
                prePlayPlayer = curPlayer;
            }
        }

        if (isWin(&players[curPlayer], PLAYER_CARD_NUM)) {
            winner = curPlayer;
            break;
        }

        curPlayer ++;

        if (curPlayer == playerNum) {
            curPlayer = 0;
        }
    }

    return winner;
}

int simulation(const Game *game) {
    Player players[PLAYER_NUM];

    return simulateGame(game, players);
}

//Return winner and the remaining card count of every player.
int simulationWithResult(const Game *game, int remaining[PLAYER_NUM]) {
    int i, j;
    int winner;
    Player players[PLAYER_NUM];

    if (remaining == NULL) {
        return -1;
    }

    //Init remaining -1 -> No loading
    for (i = 0; i < PLAYER_NUM; i ++) {
        remaining[i] = -1;
    }

    winner = simulateGame(game, players);

    //Game continue
    if (winner < 0) {
        return winner;
    }

    for (i = 0; i < game->playerNum; i ++) {
        remaining[i] = 0;

        for (j = 0; j < PLAYER_CARD_NUM; j ++) {
            if (!players[i].deckPlayer[j].isPlay) {
                remaining[i] ++;
            }
        }
    }

    return winner;
}