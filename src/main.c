#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include "deck_maneger.h"
#include "player.h"

int main() {

    srand(time(NULL));
    
    createDeck(deck);
    createPlayers(PLAYER_NUM);
    randomDeck(deck, CARD_ALL_NUM);

    dealCards(players, deck, PLAYER_NUM, PLAYER_CARD_NUM, CARD_ALL_NUM);
    displayPlayers(players, PLAYER_NUM, PLAYER_CARD_NUM);

    sortPlayerDeck(players, PLAYER_NUM, PLAYER_CARD_NUM);
    displayPlayers(players, PLAYER_NUM, PLAYER_CARD_NUM);

    countPlayerCard(players, PLAYER_NUM, PLAYER_CARD_NUM);

    cardPlan(players[0], PLAYER_CARD_NUM, CARD_FACE_RANGE);
    cardPlan(players[1], PLAYER_CARD_NUM, CARD_FACE_RANGE);
    displayPlanDeck(players, PLAYER_NUM);

    displayComb(players, PLAYER_NUM);

    return 0;
}
