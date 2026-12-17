#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include "deck_maneger.h"
#include "player.h"
#include "game.h"

int main() {
    int i;
    
    srand(time(NULL));
    
    createDeck(deck);
    createPlayers(PLAYER_NUM);
    randomDeck(deck, CARD_ALL_NUM);

    dealCards(players, deck, PLAYER_NUM, PLAYER_CARD_NUM, CARD_ALL_NUM);
    displayPlayers(players, PLAYER_NUM, PLAYER_CARD_NUM);

    sortPlayerDeck(players, PLAYER_NUM, PLAYER_CARD_NUM);
    displayPlayers(players, PLAYER_NUM, PLAYER_CARD_NUM);

    countPlayerCard(players, PLAYER_NUM, PLAYER_CARD_NUM);

    for (i = 0; i < PLAYER_NUM; i ++) {
        cardPlan(players[i], PLAYER_CARD_NUM, CARD_FACE_RANGE);
    }
    
    displayPlanDeck(players, PLAYER_NUM);

    displayComb(players, PLAYER_NUM);

    int playerPriority[5] = {BOMB, STRAIGHT, THREE, TWO, ONE};

    for (i = 0; i < PLAYER_NUM; i ++) {
        createPlayerTrend(players[i], false, true, playerPriority);
    }

    gamePlay(players);

    return 0;
}
