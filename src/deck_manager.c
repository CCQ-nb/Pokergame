#include <stdio.h>
#include <time.h>
#include <stdbool.h>
#include <stdlib.h>
#include "deck_maneger.h"
#include "player.h"

Deck decks;
Deck *deck = &decks;

const Suit SUIT[CARD_SUIT_RANGE] = {SUIT_SPADE, SUIT_HEART, SUIT_CLUB, SUIT_DIAMOND};

//init deck
void createDeck(Deck *deck) {
    int i, j;

    for (i = 0; i < CARD_FACE_RANGE; i ++) {
        for (j = 0; j < CARD_SUIT_RANGE; j ++) {

            deck->cards[(4 * i) + j].face = i + 1;
            deck->cards[(4 * i) + j].suit = SUIT[j];
            deck->cards[(4 * i) + j].isPlay = false;
            deck->cards[(4 * i) + j].comb = false;
        }
    }

    deck->top = 0;
}

void displayDeck(Deck *deck, int size) {
    int i;
    
    for (i = 0; i < size; i ++) {
        printf("%d, %d\n",deck->cards[i].face, deck->cards[i].suit);
    }
}

void randomDeck(Deck *deck, int size) {
    int i;
    Card temp;
    int indexRandom;

    for (i = size - 1; i > 0; i --) {
        indexRandom = rand() % (i + 1);
        temp = deck->cards[i];
        deck->cards[i] = deck->cards[indexRandom];
        deck->cards[indexRandom] = temp;
    }
}

void dealCards(Player *players[], Deck *deck, int playerNum, int playerCardNum, int cardAllNum) {
    int i, j;
    int leftCardNum = 0;

    for (i = 0; i < playerNum; i ++) {
        
        leftCardNum = cardAllNum - deck->top;

        //Check if left card is enough for the player.
        if (leftCardNum < playerCardNum) {
            printf("Error: No enough cards\n\n");
            exit(1);
        }

        for (j = 0; j < playerCardNum; j ++) {

            deck->cards[deck->top].isPlay = false;
            players[i]->deckPlayer[j] = deck->cards[deck->top];
            players[i]->top ++;
            deck->top ++; 
        }
    }
}
