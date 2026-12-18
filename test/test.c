#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "game.h"
#include "strategy.h"

int main(void) {
    Game game;
    Player *gamePlayers[PLAYER_NUM];
    int i;
    int winner;
    Game before;

    memset(&game, 0, sizeof(game));

    game.playerNum = PLAYER_NUM;
    game.curPlayer = 0;
    game.prePlayPlayer = 0;
    game.winner = -1;
    game.isEnd = false;

    for (i = 0; i < PLAYER_NUM; i ++) {
        gamePlayers[i] = &game.playersRecord[i];
    }

    srand(12345);
    createDeck(deck);
    randomDeck(deck, CARD_ALL_NUM);

    dealCards(gamePlayers, deck, PLAYER_NUM, PLAYER_CARD_NUM, CARD_ALL_NUM);
    sortPlayerDeck(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);

    for (i = 0; i < PLAYER_NUM; i ++) {
        cardPlan(gamePlayers[i], PLAYER_CARD_NUM, CARD_FACE_RANGE);
    }

    int playerPriority[5] = {BOMB, STRAIGHT, THREE, TWO, ONE};

    for (i = 0; i < PLAYER_NUM; i ++) {
        createPlayerTrend(gamePlayers[i], false, true, playerPriority);
    }

    //save game before
    memcpy(&before, &game, sizeof(Game));

    winner = simulation(&game);

    printf("simulation winner = %d\n", winner);

    if (winner < 0 || winner >= PLAYER_NUM) {
        printf("FAIL: invalid winner\n");
        return 1;
    }

    if (memcmp(&before, &game, sizeof(Game)) != 0) {
        printf("FAIL: simulation modified the original Game\n");
        return 1;
    }

    printf("PASS: simulation finished and original Game is unchanged\n");

    return 0;
}