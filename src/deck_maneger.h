#ifndef DECK_MANEGER_H
#define DECK_MANEGER_H

#include <stdbool.h>

#define CARD_SUIT_RANGE 4
#define CARD_FACE_RANGE 13
#define CARD_ALL_NUM 52


typedef struct Player Player; 

typedef enum {
    SUIT_SPADE,
    SUIT_HEART,
    SUIT_CLUB,
    SUIT_DIAMOND
} Suit;

/* 
face: 1->A, 2->2, ... , 11->J, ...
suit: 0->Spade , 1->Heart, ...
*/
typedef struct Card{
    int face;
    int suit;
    bool comb;
    bool isPlay;
} Card;

typedef struct Deck{
    Card cards[CARD_ALL_NUM];
    int top;
} Deck;


extern Deck decks;
extern Deck *deck;
extern void createDeck(Deck *deck);
extern void displayDeck(Deck *deck, int size);
extern void randomDeck(Deck *deck, int size);
extern void dealCards(Player *players[], Deck *deck, int playerNum, int playerCardNum, int cardAllNum);

#endif