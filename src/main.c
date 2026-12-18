#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "deck_maneger.h"
#include "player.h"
#include "game.h"
#include "experiment.h"



#define RUN_MODE_EXPERIMENT 0      //Batch experiment
#define RUN_MODE_SINGLE_GAME 1    //Single game 
 
//Default batch experiment
#define RUN_MODE RUN_MODE_EXPERIMENT

int main(void) {
    int i;
    Game game = {0};
    Player *gamePlayers[PLAYER_NUM];

    if (RUN_MODE == RUN_MODE_EXPERIMENT) {
        return runExperiment();
    }

    srand(time(NULL));

    game.playerNum = PLAYER_NUM;
    game.curPlayer = 0;
    game.prePlayPlayer = 0;
    game.winner = -1;
    game.isEnd = false;

    for (i = 0; i < PLAYER_NUM; i ++) {
        gamePlayers[i] = &game.playersRecord[i];
    }

    createDeck(deck);
    randomDeck(deck, CARD_ALL_NUM);

    dealCards(gamePlayers, deck, PLAYER_NUM, PLAYER_CARD_NUM, CARD_ALL_NUM);
    displayPlayers(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);

    sortPlayerDeck(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);
    displayPlayers(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);

    countPlayerCard(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);

    for (i = 0; i < PLAYER_NUM; i ++) {
        cardPlan(gamePlayers[i], PLAYER_CARD_NUM, CARD_FACE_RANGE);
    }

    displayPlanDeck(gamePlayers, PLAYER_NUM);

    displayComb(gamePlayers, PLAYER_NUM);

    int playerPriority[5] = {BOMB, STRAIGHT, THREE, TWO, ONE};

    for (i = 0; i < PLAYER_NUM; i ++) {
        createPlayerTrend(gamePlayers[i], false, true, playerPriority);
    }

    gamePlay(&game);

    return 0;
}