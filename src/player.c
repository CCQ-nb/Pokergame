#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "player.h"
#include "deck_maneger.h"

Player *players[PLAYER_NUM];

void createPlayers(int playerNum) {
    int i; 

    for (i = 0; i < playerNum; i ++) {

        Player *player = (Player*)malloc(sizeof(Player));

        player->top = 0;

        players[i] = player;
    }
}

char showFace(int face) {

    char show;

    //face 2-9
    if ((face >= 2) && (face < 10)) {

        show = face + '0';
    }
    else{
        switch(face) {

        case 1 :          
            show = 'A';
            break;
        case 11:           
            show = 'J';
            break;
        case 12:
            show = 'Q';
            break;
        case 13:
            show = 'K';
            break;
        default:
            show = '-';     //error
            break;
        }
    }

    return show;
}

void displayPlayers(Player *players[], int playerNum, int playerCardNum) {
    int i, j;
    char show;

    //display sequence
    for(i = 0; i < playerNum; i ++) {

        printf("Player_%c:  [", (char)('A' + i));

        for (j = 0; j < playerCardNum; j ++) {

            //face'10'
            if (players[i]->deckPlayer[j].face == 10) {

                if (j == playerCardNum - 1) {
                    printf(
                        "10.%d]",
                        players[i]->deckPlayer[j].suit
                    );
                }
                else {
                    printf(
                        "10.%d, ",
                        players[i]->deckPlayer[j].suit
                    );
                }

                continue;
            }

            show = showFace(players[i]->deckPlayer[j].face);

            if (j == playerCardNum - 1) {
                printf(
                    "%c.%d]",
                    show, 
                    players[i]->deckPlayer[j].suit
                );
            }
            else {
                printf(
                    "%c.%d, ",
                    show, 
                    players[i]->deckPlayer[j].suit
                );
            }
        }

        printf("\n");
    }

}

void sortPlayerDeck(Player *players[], int playerNum, int playerCardNum) {
    int i, j, k;

    Card tempCard;

    for (i = 0; i < playerNum; i ++) {

        for (k = 0; k < playerCardNum - 1; k ++) {

            for (j = 0; j < playerCardNum - 1 - k; j ++) {

                if (players[i]->deckPlayer[j].face > players[i]->deckPlayer[j + 1].face) {

                    tempCard = players[i]->deckPlayer[j];
                    players[i]->deckPlayer[j] = players[i]->deckPlayer[j + 1];
                    players[i]->deckPlayer[j + 1] = tempCard;
                }
            }
        }
    }

}

void countPlayerCard(Player *players[], int playerNum, int playerCardNum) {
    int i, j;
    int face;
    char show;

    for(i = 0; i < playerNum; i ++) {

        int countFace[PLAYER_CARD_NUM] = {0};
        int countSeq1[PLAYER_CARD_NUM] = {0};
        int countCount[PLAYER_CARD_NUM] = {0};
        int faceCurrent = 0;
        int countType = 0;
        int countNum = 0;

        printf("Player_%c:  cardFaceStat\n", (65 + i));

        for (j = 0; j < playerCardNum; j ++) {

            face = players[i]->deckPlayer[j].face;

            if (faceCurrent == 0) {

                faceCurrent = face;
                countFace[countType] = face;
                countSeq1[countType] = j;
                
                countNum ++;
                countType ++;

                continue;
            }

            if (face != faceCurrent) {

                countCount[countType - 1] = countNum;

                faceCurrent = face;
                countFace[countType] = face;
                countSeq1[countType] = j;

                countNum = 1;
                countType ++;
                
            }
            else {
                countNum ++;
            }

            if (j == playerCardNum - 1) {
                countCount[countType - 1] = countNum;
            }
        }

        memcpy(players[i]->countFace, countFace, sizeof(players[i]->countFace));
        memcpy(players[i]->countSeq1, countSeq1, sizeof(players[i]->countSeq1));
        memcpy(players[i]->countCount, countCount, sizeof(players[i]->countCount));
        
        printf("    face:  [");

        for (j = 0; j < playerCardNum; j ++) {

            face = countFace[j];

            if (j == playerCardNum - 1) {

                if (face == 0) {
                    printf("-]");
                    printf("\n");
                    continue;
                }
                if (face == 10) {
                    printf("10]");
                    printf("\n");
                    continue;
                }
                
                show = showFace(face);
                printf("%c]", show);
                printf("\n");

            }
            else {

                if (face == 0) {
                    printf("-, ");
                    continue;
                }
                if (face == 10) {
                    printf("10, ");
                    continue;
                }
                
                show = showFace(face);
                printf("%c, ", show);
                
            }
        }


        printf("    seq1:  [");

        for (j = 0; j < playerCardNum; j ++) {
            int seq1 = countSeq1[j];

            if (j == playerCardNum - 1) {
                printf("%d]", seq1);
                printf("\n");
            }
            else {
                printf("%d, ", seq1);
            }
        }


        printf("   count:  [");

        for (j = 0; j < playerCardNum; j ++) {
            int count = countCount[j];

            if (j == playerCardNum - 1) {
                printf("%d]", count);
                printf("\n");
            }
            else {
                printf("%d, ", count);
            }
        }
        

        printf("Total %d distinct faces are found in Player_%c\n", countType, (65 + i));
    }
}

void cardPlan(Player *player, int playerCardNum) {
    int i, j;
    int seq;
    int countPlan = 0;
    int oneFaceNum;
    Comb comb;
    Card three[3];
    Card two[2];
    Card one[1];

    //Init the combPlan and deckPlan.
    memset(player->combPlan, 0, sizeof(player->combPlan));
    memset(player->deckPlan, 0, sizeof(player->deckPlan));

    for (i = 0; i < playerCardNum; i ++) {

        //The specific face's quantity.
        oneFaceNum = player->countCount[i];

        //Three same card.
        if (oneFaceNum == 3) {

            seq = player->countSeq1[i];

            memset(&comb, 0, sizeof(comb));
            comb.combId = THREE;
            comb.cardNum = 3;
            comb.maxFace = player->countFace[i];

            for (j = 0; j < comb.cardNum; j ++) {
                three[j] = player->deckPlayer[seq + j];
                comb.seqInDeck[j] = seq + j;
            }

            memcpy(player->deckPlan[countPlan], three, sizeof(three));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    for (i = 0; i < playerCardNum; i ++) {

        oneFaceNum = player->countCount[i];

        //Two same card.
        if (oneFaceNum == 2) {

            seq = player->countSeq1[i];

            memset(&comb, 0, sizeof(comb));
            comb.combId = TWO;
            comb.cardNum = 2;
            comb.maxFace = player->countFace[i];

            for (j = 0; j < comb.cardNum; j ++) {
                two[j] = player->deckPlayer[seq + j];
                comb.seqInDeck[j] = seq + j;
            }

            memcpy(player->deckPlan[countPlan], two, sizeof(two));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    for (i = 0; i < playerCardNum; i ++) {

        oneFaceNum = player->countCount[i];

        //One card.
        if (oneFaceNum == 1) {

            seq = player->countSeq1[i];

            memset(&comb, 0, sizeof(comb));
            comb.combId = ONE;
            comb.cardNum = 1;
            comb.maxFace = player->countFace[i];

            for (j = 0; j < comb.cardNum; j ++) {
                one[j] = player->deckPlayer[seq + j];
                comb.seqInDeck[j] = seq + j;
            }

            memcpy(player->deckPlan[countPlan], one, sizeof(one));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    player->countPlan = countPlan;
}

void displayPlanDeck(Player *players[], int playerNum) {
    int i, j, k;
    int face;
    int suit;
    int size;

    //Player
    for (i = 0; i < playerNum; i ++) {

        printf("\nPlan results :\n");
        printf("Player_%c:  {", (65 + i));

        //Comb
        for (j = 0; j < (players[i]->countPlan); j ++) {

            face = players[i]->deckPlan[j][0].face;

            //Comb size: look the face up in countFace/countCount
            size = 0;

            for (k = 0; k < PLAYER_CARD_NUM; k ++) {

                if (players[i]->countFace[k] == face) {
                    size = players[i]->countCount[k];
                    break;
                }
            }

            if (size <= 0) {
                size = 1;
            }

            printf("[");

            //Card
            for (k = 0; k < size; k ++) {

                suit = players[i]->deckPlan[j][k].suit;

                if (face == 10) {
                    printf("10.%d", suit);
                }
                else {
                    char show = showFace(face);
                    printf("%c.%d", show, suit);
                }

                if (k < size - 1) {
                    printf(", ");
                }
            }

            printf("]");

            if (j < (players[i]->countPlan - 1)) {
                printf(", ");
            }
        }

        printf("}\n");
    }
}

void displayComb(Player *players[], int playerNum) {

    int i, j;

    printf("\n\nPlayer Comb:\n");

    for (i = 0; i < playerNum; i ++) {

        printf("Player_%c", (65 + i));

        for (j = 0; j < players[i]->countPlan; j ++) {

            printf("(ID: %d, MaxFace: %d, Seq1: %d)", 
                   players[i]->combPlan[j].combId, 
                   players[i]->combPlan[j].maxFace,
                   players[i]->combPlan[j].seqInDeck[0]
            );
        }

        printf("\n");
    }
}