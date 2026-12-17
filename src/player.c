#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "player.h"
#include "deck_maneger.h"

Player *players[PLAYER_NUM];

//Init player
void createPlayers(int playerNum) {
    int i; 

    for (i = 0; i < playerNum; i ++) {

        Player *player = (Player*)malloc(sizeof(Player));

        player->top = 0;

        players[i] = player;
    }
}

//Determine player's preferences
void createPlayerTrend(Player *player, bool isPlayHigh, bool isPlayLong, int playPriority[]) {
    player->isPlayHigh = isPlayHigh;
    player->isPlayLong = isPlayLong;
    
    memcpy(player->playPriority, playPriority, sizeof(player->playPriority));
}

//Change Face from int to char(No 10)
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
            show = '-';   
            break;
        }
    }

    return show;
}

//Show initial deck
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

//Sort deck from smallest to largest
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

//Count unplayed cards of each face.
void countPlayerCardOne(Player *player, int playerCardNum) {
    int i;
    int countType = 0;
    int face;

    memset(player->countFace, 0, sizeof(player->countFace));
    memset(player->countSeq1, 0, sizeof(player->countSeq1));
    memset(player->countCount, 0, sizeof(player->countCount));

    for (i = 0; i < playerCardNum; i ++) {

        if (player->deckPlayer[i].isPlay) {
            continue;
        }

        face = player->deckPlayer[i].face;

        if (countType == 0 || player->countFace[countType - 1] != face) {
            player->countFace[countType] = face;
            player->countSeq1[countType] = i;
            player->countCount[countType] = 1;
            countType ++;
        }
        else {
            player->countCount[countType - 1] ++;
        }
    }
}

//Count player's deck 
//Face Seq1 Quantity
void countPlayerCard(Player *players[], int playerNum, int playerCardNum) {
    int i, j;
    int face;
    int countType;
    char show;

    for(i = 0; i < playerNum; i ++) {

        countPlayerCardOne(players[i], playerCardNum);

        countType = 0;

        for (j = 0; j < CARD_FACE_RANGE; j ++) {
            if (players[i]->countFace[j] != 0) {
                countType ++;
            }
        }

        printf("Player_%c:  cardFaceStat\n", (65 + i));

        printf("    face:  [");

        for (j = 0; j < CARD_FACE_RANGE; j ++) {

            face = players[i]->countFace[j];

            if (j == CARD_FACE_RANGE - 1) {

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

        for (j = 0; j < CARD_FACE_RANGE; j ++) {
            int seq1 = players[i]->countSeq1[j];

            if (j == CARD_FACE_RANGE - 1) {
                printf("%d]", seq1);
                printf("\n");
            }
            else {
                printf("%d, ", seq1);
            }
        }


        printf("   count:  [");

        for (j = 0; j < CARD_FACE_RANGE; j ++) {
            int count = players[i]->countCount[j];

            if (j == CARD_FACE_RANGE - 1) {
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
//Plan comb
//Temporary Priority: Bomb Straight Three Tow One
void cardPlan(Player *player, int playerCardNum, int cardFaceRange) {
    int i, j, k;
    int seq;
    int unused;
    int countPlan = 0;
    int face;
    Comb comb;
    Card bomb[4];
    Card three[3];
    Card two[2];
    Card one[1];

    //Refresh face statistics: only unplayed cards are counted.
    countPlayerCardOne(player, playerCardNum);

    //Init the combPlan and deckPlan.
    memset(player->combPlan, 0, sizeof(player->combPlan));
    memset(player->deckPlan, 0, sizeof(player->deckPlan));

    //Played cards are unavailable. Reset comb marks of all other cards.
    for (i = 0; i < playerCardNum; i ++) {
        player->deckPlayer[i].comb = player->deckPlayer[i].isPlay;
    }

    //Bomb: priority 1.
    for (i = 0; i < playerCardNum; i ++) {

        if (player->countCount[i] != 4) {
            continue;
        }

        face = player->countFace[i];

        memset(&comb, 0, sizeof(comb));
        comb.combId = BOMB;
        comb.cardNum = 4;
        comb.maxFace = face;

        k = 0;

        for (j = 0; j < playerCardNum; j ++) {
            if (!player->deckPlayer[j].isPlay &&
                !player->deckPlayer[j].comb &&
                player->deckPlayer[j].face == face) {
                player->deckPlayer[j].comb = true;
                bomb[k] = player->deckPlayer[j];
                comb.seqInDeck[k] = j;
                k ++;
            }
        }

        memcpy(player->deckPlan[countPlan], bomb, sizeof(bomb));
        player->combPlan[countPlan] = comb;

        countPlan ++;
    }

    //Straight: priority 2, only use cards not already taken by bombs.
    while (1) {

        comb = findStraight(player, cardFaceRange);

        if (comb.cardNum == 0) {
            break;
        }

        Card straight[comb.cardNum];

        for (j = 0; j < comb.cardNum; j ++) {
            seq = comb.seqInDeck[j];
            straight[j] = player->deckPlayer[seq];
        }

        memcpy(player->deckPlan[countPlan], straight, sizeof(straight));
        player->combPlan[countPlan] = comb;

        countPlan ++;
    }

    //Three same card: priority 3, only use unused cards.
    for (i = 0; i < playerCardNum; i ++) {

        if (player->countFace[i] == 0) {
            continue;
        }

        unused = 0;

        for (j = 0; j < playerCardNum; j ++) {
            if (!player->deckPlayer[j].isPlay &&
                !player->deckPlayer[j].comb &&
                player->deckPlayer[j].face == player->countFace[i]) {
                unused ++;
            }
        }

        if (unused == 3) {

            face = player->countFace[i];

            memset(&comb, 0, sizeof(comb));
            comb.combId = THREE;
            comb.cardNum = 3;
            comb.maxFace = face;

            k = 0;

            for (j = 0; j < playerCardNum; j ++) {
                if (!player->deckPlayer[j].isPlay &&
                    !player->deckPlayer[j].comb &&
                    player->deckPlayer[j].face == face) {

                    player->deckPlayer[j].comb = true;

                    three[k] = player->deckPlayer[j];
                    comb.seqInDeck[k] = j;
                    k ++;
                }
            }

            memcpy(player->deckPlan[countPlan], three, sizeof(three));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    //Two same card: priority 4, only use unused cards.
    for (i = 0; i < playerCardNum; i ++) {

        if (player->countFace[i] == 0) {
            continue;
        }

        unused = 0;

        for (j = 0; j < playerCardNum; j ++) {
            if (!player->deckPlayer[j].isPlay &&
                !player->deckPlayer[j].comb &&
                player->deckPlayer[j].face == player->countFace[i]) {
                unused ++;
            }
        }

        if (unused == 2) {

            face = player->countFace[i];

            memset(&comb, 0, sizeof(comb));
            comb.combId = TWO;
            comb.cardNum = 2;
            comb.maxFace = face;

            k = 0;

            for (j = 0; j < playerCardNum; j ++) {
                if (!player->deckPlayer[j].isPlay &&
                    !player->deckPlayer[j].comb &&
                    player->deckPlayer[j].face == face) {

                    player->deckPlayer[j].comb = true;

                    two[k] = player->deckPlayer[j];
                    comb.seqInDeck[k] = j;
                    k ++;
                }
            }

            memcpy(player->deckPlan[countPlan], two, sizeof(two));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    //One card: priority 5, every remaining unused card becomes a single.
    for (i = 0; i < playerCardNum; i ++) {

        if (!player->deckPlayer[i].isPlay &&
            !player->deckPlayer[i].comb) {

            memset(&comb, 0, sizeof(comb));
            comb.combId = ONE;
            comb.cardNum = 1;
            comb.maxFace = player->deckPlayer[i].face;
            comb.seqInDeck[0] = i;

            one[0] = player->deckPlayer[i];

            player->deckPlayer[i].comb = true;

            memcpy(player->deckPlan[countPlan], one, sizeof(one));
            player->combPlan[countPlan] = comb;

            countPlan ++;
        }
    }

    player->countPlan = countPlan;
}
//Show planed deck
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

            size = players[i]->combPlan[j].cardNum;

            printf("[");

            //Card
            for (k = 0; k < size; k ++) {

                face = players[i]->deckPlan[j][k].face;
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

//Find available seq in player deck for specific face(Version Comb)
int findSeqInDeck(Player *player, int face, int cardFaceRange) {
    int i;

    (void)cardFaceRange;

    for (i = 0; i < PLAYER_CARD_NUM; i ++) {

        if (!player->deckPlayer[i].isPlay &&
            !player->deckPlayer[i].comb &&
            player->deckPlayer[i].face == face) {
            player->deckPlayer[i].comb = true;
            return i;
        }
    }

    //No available Card
    return -1;
}
//Show planed comb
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

//Find Straight
Comb findStraight(Player *player, int cardFaceRange) {
    int i, j, seq;
    int playerCardCount[cardFaceRange];
    int bestLen = 0;
    int bestStart = 0;
    int curLen = 0;
    int curStart = 0;
    Comb comb;

    memset(&comb, 0, sizeof(comb));
    memset(playerCardCount, 0, sizeof(playerCardCount));

    //Find available Card
    for (i = 0; i < PLAYER_CARD_NUM; i ++) {
        if (!player->deckPlayer[i].isPlay &&
            !player->deckPlayer[i].comb) {
            playerCardCount[player->deckPlayer[i].face - 1] ++;
        }
    }

    //Find longest one
    for (i = 0; i < cardFaceRange; i ++) {

        if (playerCardCount[i] > 0) {
            if (curLen == 0) {
                curStart = i;
            }
            curLen ++;

            if (curLen > bestLen) {
                bestLen = curLen;
                bestStart = curStart;
            }
        }
        else {
            curLen = 0;
        }
    }

    if (bestLen < 3) {
        return comb;
    }

    comb.combId = STRAIGHT;
    comb.cardNum = bestLen;
    comb.maxFace = bestStart + bestLen;

    for (j = 0; j < bestLen; j ++) {
        seq = findSeqInDeck(player, bestStart + 1 + j, cardFaceRange);
        if (seq < 0) {
            comb.cardNum = 0;
            return comb;
        }
        comb.seqInDeck[j] = seq;
    }

    return comb;
}

//Play first(No previous Comb)
Comb playFirst(Player *player, int combNum) {
    int i, j;
    int combTendency;
    int targetSeq = -1;
    Comb targetComb;
    Comb curComb;

    memset(&targetComb, 0, sizeof(targetComb));
    memset(&curComb, 0, sizeof(curComb));

    for (i = 0; i < combNum; i ++) {

        combTendency = player->playPriority[i];

        //Try the next priority if this one has no available comb.
        memset(&targetComb, 0, sizeof(targetComb));
        targetSeq = -1;

        //Comb
        for (j = 0; j < player->countPlan; j ++) {

            if (player->combPlan[j].combId == combTendency && !(player->combPlan[j].isPlay)) {

                //The first match is the base of this priority.
                if (targetSeq == -1) {
                    targetComb = player->combPlan[j];
                    targetSeq = j;
                    continue;
                }

                curComb = player->combPlan[j];

                //Consider length of straight
                if (combTendency == STRAIGHT) {

                    //Prefer to play longer straight
                    if (player->isPlayLong) {

                        if (targetComb.cardNum != curComb.cardNum) {

                            if (targetComb.cardNum < curComb.cardNum) {
                                targetComb = curComb;
                                targetSeq = j;
                            }
                        }
                        else {

                            //Prefer to play cards with higher points
                            if (player->isPlayHigh) {

                                if (targetComb.maxFace < curComb.maxFace) {
                                    targetComb = curComb;
                                    targetSeq = j;
                                }
                            }
                            else {
                                if (targetComb.maxFace > curComb.maxFace) {
                                    targetComb = curComb;
                                    targetSeq = j;
                                }
                            }
                        }
                    }
                    else {
                        if (targetComb.cardNum != curComb.cardNum) {

                            if (targetComb.cardNum > curComb.cardNum) {
                                targetComb = curComb;
                                targetSeq = j;
                            }
                        }
                        else {

                            //Prefer to play cards with higher points
                            if (player->isPlayHigh) {

                                if (targetComb.maxFace < curComb.maxFace) {
                                    targetComb = curComb;
                                    targetSeq = j;
                                }
                            }
                            else {
                                if (targetComb.maxFace > curComb.maxFace) {
                                    targetComb = curComb;
                                    targetSeq = j;
                                }
                            }
                        }
                    }
                }
                else {
                    //Prefer to play cards with higher points
                    if (player->isPlayHigh) {

                        if (targetComb.maxFace < curComb.maxFace) {
                            targetComb = curComb;
                            targetSeq = j;
                        }
                    }
                    else {
                        if (targetComb.maxFace > curComb.maxFace) {
                            targetComb = curComb;
                            targetSeq = j;
                        }
                    }
                }
            }
        }

        //No match for this priority, try the next one.
        if (targetSeq == -1) {
            continue;
        }

        break;
    }

    //update comb and card state
    if (targetSeq != -1) {

        player->combPlan[targetSeq].isPlay = true;

        for (i = 0; i < player->combPlan[targetSeq].cardNum; i ++) {
            player->deckPlayer[player->combPlan[targetSeq].seqInDeck[i]].isPlay = true;
        }
    }

    return targetComb;
}

//Find the smallest straight that has the same length as combPre and a bigger
//maxFace. It is extracted from the player's unplayed cards, not from combPlan.
//The selected cards are marked isPlay.
static Comb findStraightToBeat(Player *player, Comb combPre, int cardFaceRange) {
    int i, j;
    int needLen = combPre.cardNum;
    int maxFace;
    int startFace = 0;
    int face;
    int seq;
    int found = 0;
    Comb comb;

    memset(&comb, 0, sizeof(comb));

    if (needLen <= 0) {
        return comb;
    }

    //"Just a little bigger": find the smallest maxFace bigger than combPre.maxFace.
    for (maxFace = combPre.maxFace + 1; maxFace <= cardFaceRange; maxFace ++) {

        startFace = maxFace - needLen + 1;

        if (startFace < 1) {
            continue;
        }

        found = 1;

        //Every face in this window must have at least one unplayed card.
        for (face = startFace; face <= maxFace; face ++) {

            int haveFace = 0;

            for (i = 0; i < PLAYER_CARD_NUM; i ++) {
                if (!player->deckPlayer[i].isPlay &&
                    player->deckPlayer[i].face == face) {
                    haveFace = 1;
                    break;
                }
            }

            if (!haveFace) {
                found = 0;
                break;
            }
        }

        if (found) {
            break;
        }
    }

    if (!found) {
        return comb;
    }

    comb.combId = STRAIGHT;
    comb.cardNum = needLen;
    comb.maxFace = maxFace;

    for (j = 0; j < needLen; j ++) {
        seq = -1;

        for (i = 0; i < PLAYER_CARD_NUM; i ++) {
            if (!player->deckPlayer[i].isPlay &&
                player->deckPlayer[i].face == startFace + j) {
                seq = i;
                break;
            }
        }

        if (seq < 0) {
            memset(&comb, 0, sizeof(comb));
            return comb;
        }

        comb.seqInDeck[j] = seq;
    }

    for (j = 0; j < needLen; j ++) {
        player->deckPlayer[comb.seqInDeck[j]].isPlay = true;
    }

    comb.isPlay = true;

    return comb;
}

//Find same comb First otherwise Bomb. No match -> "give up"
Comb playSecond(Player *player, Comb combPre) {
    int i;
    int combIdPre;
    int targetSeq = -1;
    Comb targetComb;
    Comb curComb;

    memset(&targetComb, 0, sizeof(targetComb));
    memset(&curComb, 0, sizeof(curComb));

    combIdPre = combPre.combId;

    //Straight: must be the same length and have a bigger maxFace.
    //Extract it from unplayed cards, then replan the remaining cards.
    if (combIdPre == STRAIGHT) {

        targetComb = findStraightToBeat(player, combPre, CARD_FACE_RANGE);

        if (targetComb.cardNum != 0) {
            cardPlan(player, PLAYER_CARD_NUM, CARD_FACE_RANGE);
            return targetComb;
        }
    }
    //One Two Three (Bomb is handled by the same-type branch too)
    else {

        for (i = 0; i < player->countPlan; i ++) {

            int combId = player->combPlan[i].combId;
            int maxFace = player->combPlan[i].maxFace;
            int combFacePre = combPre.maxFace;

            if (combId == combIdPre && maxFace > combFacePre && !(player->combPlan[i].isPlay)) {

                if (targetSeq == -1) {
                    targetComb = player->combPlan[i];
                    targetSeq = i;
                    continue;
                }
                else {
                    curComb = player->combPlan[i];
                }

                //Prefer to play cards with higher points
                if (player->isPlayHigh) {

                    if (targetComb.maxFace < curComb.maxFace) {
                        targetComb = curComb;
                        targetSeq = i;
                    }
                }
                else {
                    if (targetComb.maxFace > curComb.maxFace) {
                        targetComb = curComb;
                        targetSeq = i;
                    }
                }
            }
        }
    }

    //No same match. Find Bomb
    if (targetComb.maxFace == 0 && combIdPre != BOMB) {

        for (i = 0; i < player->countPlan; i ++) {

            if (player->combPlan[i].combId == BOMB && !(player->combPlan[i].isPlay)) {

                if (targetSeq == -1) {
                    targetComb = player->combPlan[i];
                    targetSeq = i;
                    continue;
                }
                else {
                    curComb = player->combPlan[i];
                }

                //Prefer to play cards with higher points
                if (player->isPlayHigh) {

                    if (targetComb.maxFace < curComb.maxFace) {
                        targetComb = curComb;
                        targetSeq = i;
                    }
                }
                else {

                    if (targetComb.maxFace > curComb.maxFace) {
                        targetComb = curComb;
                        targetSeq = i;
                    }
                }
            }
        }
    }

    //update comb and card state
    if (targetSeq != -1) {

        player->combPlan[targetSeq].isPlay = true;

        for (i = 0; i < player->combPlan[targetSeq].cardNum; i ++) {
            player->deckPlayer[player->combPlan[targetSeq].seqInDeck[i]].isPlay = true;
        }
    }

    return targetComb;
}