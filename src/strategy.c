#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "player.h"
#include "deck_maneger.h"
#include "game.h"
#include "strategy.h"

#define MAX_CANDIDATE_ACTIONS 64


//Pass priority is samllest
#define PASS_TIE_PRIORITY 6         

typedef struct {
    Comb comb;

    //Three state 
    //(>= 0 -> from combPLan) 
    //(-1 and isPass = false -> rePLanStraight)
    //(-1 and isPass = true -> pass)
    int planIndex;      
    bool isPass;
} CandidateAction;

int simulateGameInternal(Game *game, Player players[PLAYER_NUM], bool allowPrediction);
bool strategyStepForced(Game *game, CandidateAction *candidate, int *actor, Comb *action);
Comb choosePlayerDAction(Game *game);
int buildUnknownCards(Game *game, PublicInfo *info, Card unknown[CARD_ALL_NUM]);
bool buildSampledWorld(Game *game, PublicInfo *info, Card unknown[CARD_ALL_NUM], int unknownCount, Game *world);
void addCandidate(CandidateAction candidates[], int *count, Comb comb, int planIndex);
void addStraightCandidates(Player *player,Comb *combPre, CandidateAction candidates[], int *count);
int generateCandidates(Game *game, Player *player, CandidateAction candidates[]);
void applyCandidate(Player *player, CandidateAction *candidate);
int simulateAfterCandidate(Game *state, CandidateAction *candidate);
bool candidateBetterOnTie(CandidateAction *a, CandidateAction *b);

//Record the public card information from the current Game state
//Scan every player, record player's public deck information(the num of every face that isPlay)
void recordPublicInfo(Game *game, PublicInfo *info) {
    int i;
    int j;
    int face;
    Card *card;

    memset(info, 0, sizeof(*info));

    for (i = 0; i < game->playerNum && i < PLAYER_NUM; i ++) {
        for (j = 0; j < PLAYER_CARD_NUM; j ++) {
            card = &game->playersRecord[i].deckPlayer[j];

            if (card->isPlay) {
                face = (card->face - 1);
                if (face >= 0 && face < CARD_FACE_RANGE) {
                    info->playedFace[face] ++;
                }
            }
            else {
                info->remainingPlayer[i] ++;
            }
        }
    }

    for (i = 0; i < CARD_FACE_RANGE; i ++) {
        info->remainingFace[i] = CARD_SUIT_RANGE - (info->playedFace[i]);
    }
}

//Random card
void shuffleCards(Card cards[], int count) {
    int i;
    int j;
    Card temp;

    for (i = count - 1; i > 0; i --) {
        j = rand() % (i + 1);
        temp = cards[i];
        cards[i] = cards[j];
        cards[j] = temp;
    }
}


//Build the list of cards that are not in player D's hand and have not been played.
int buildUnknownCards(Game *game, PublicInfo *info, Card unknown[CARD_ALL_NUM]) {
    bool known[CARD_ALL_NUM];
    int ownFace[CARD_FACE_RANGE];
    int unknownFace[CARD_FACE_RANGE];
    int i, j;
    int face;
    int suit;
    int id;
    int count = 0;
    int opponentRemaining = 0;
    Player *me;

    me = &game->playersRecord[PREDICTION_PLAYER_INDEX];
    memset(known, 0, sizeof(known));
    memset(ownFace, 0, sizeof(ownFace));
    memset(unknownFace, 0, sizeof(unknownFace));

    //D's current hand is known to D.
    for (j = 0; j < PLAYER_CARD_NUM; j ++) {

        Card *card = &me->deckPlayer[j];

        if (!(card->isPlay)) {

            //locate the card
            id = (card->face - 1) * CARD_SUIT_RANGE + card->suit;

            if (id < 0 || id >= CARD_ALL_NUM) {
                return -1;
            }

            known[id] = true;
            ownFace[(card->face - 1)] ++;
        }
    }

    //All played cards are public.
    for (i = 0; i < (game->playerNum); i ++) {

        for (j = 0; j < PLAYER_CARD_NUM; j ++) {

            Card *card = &game->playersRecord[i].deckPlayer[j];

            if (card->isPlay) {

                //locate the card
                id = (card->face - 1) * CARD_SUIT_RANGE + card->suit;

                if (id < 0 || id >= CARD_ALL_NUM) {
                    return -1;
                }

                known[id] = true;
            }
        }
    }

    //Init unknown card
    for (face = 1; face <= CARD_FACE_RANGE; face ++) {

        for (suit = 0; suit < CARD_SUIT_RANGE; suit ++) {

            id = (face - 1) * CARD_SUIT_RANGE + suit;

            if (!known[id]) {

                unknown[count].face = face;
                unknown[count].suit = suit;
                unknown[count].comb = false;
                unknown[count].isPlay = false;

                count ++;
                unknownFace[face - 1] ++;
            }
        }
    }

    //Check if unknown cards equal to all opponent's remaining card
    for (i = 0; i < (game->playerNum); i ++) {

        //Opponent
        if (i != PREDICTION_PLAYER_INDEX) {
            opponentRemaining += info->remainingPlayer[i];
        }
    }

    if (count != opponentRemaining) {
        return -1;
    }

    //Check if unknown face equal to remianing face
    for (face = 0; face < CARD_FACE_RANGE; face ++) {
        if (unknownFace[face] + ownFace[face] != info->remainingFace[face]) {
            return -1;
        }
    }

    return count;
}

//Create one possible Game state.
//replace every opponent's unplayed cards with a random partition of the unknown cards.
bool buildSampledWorld(Game *game, PublicInfo *info, Card unknown[CARD_ALL_NUM], int unknownCount, Game *world) {
    Card shuffled[CARD_ALL_NUM];
    int i, j;
    int pos = 0;

    memcpy(shuffled, unknown, sizeof(Card) * unknownCount);
    shuffleCards(shuffled, unknownCount);
    *world = *game;

    for (i = 0; i < (game->playerNum); i ++) {

        Player *player;
        Player *one[1];
        int assigned = 0;

        //Jump D itself
        if (i == PREDICTION_PLAYER_INDEX) {
            continue;
        }

        player = &(world->playersRecord[i]);

        for (j = 0; j < PLAYER_CARD_NUM; j ++) {

            //Keep card that is real play
            if (!(player->deckPlayer[j].isPlay)) {

                if (pos >= unknownCount) {
                    return false;
                }

                player->deckPlayer[j] = shuffled[pos ++];
                player->deckPlayer[j].isPlay = false;
                player->deckPlayer[j].comb = false;
                assigned ++;
            }
        }

        if (assigned != info->remainingPlayer[i]) {
            return false;
        }

        //create array to suit the function
        one[0] = player;

        //The opponent's cards now is Chaos
        //So resort and replan
        sortPlayerDeck(one, 1, PLAYER_CARD_NUM);
        cardPlan(player, PLAYER_CARD_NUM, CARD_FACE_RANGE);
    }

    //Check if all the cards have been assigned
    if (pos != unknownCount) {
        return false;
    }

    return true;
}

//Put candidateAction in to array
void addCandidate(CandidateAction candidates[], int *count, Comb comb, int planIndex) {

    candidates[*count].comb = comb;
    candidates[*count].planIndex = planIndex;
    candidates[*count].isPass = (comb.cardNum == 0)? true : false;
    *count = *count + 1;
}

//Consider CandidateAction of straight
//same length and bigger straight or bomb or pass
//Add the findComb into candidates
void addStraightCandidates(Player *player, Comb *combPre, CandidateAction candidates[], int *count) {
    int length;
    int maxFace;
    int startFace;
    int index;
    int face;
    int i;
    int seq;
    int isFind;
    Comb comb;


    length = combPre->cardNum;

    //Ensure maxFace is bigger than pre straight
    for (maxFace = (combPre->maxFace + 1); maxFace <= CARD_FACE_RANGE; maxFace ++) {

        startFace = maxFace - length + 1;

        if (startFace < 1) {
            continue;
        }

        memset(&comb, 0, sizeof(comb));
        comb.combId = STRAIGHT;
        comb.maxFace = maxFace;
        comb.cardNum = length;
        isFind = 1;

        //search face
        for (index = 0; index < length; index ++) {

            face = startFace + index;
            seq = -1;

            //search avalable card
            for (i = 0; i < PLAYER_CARD_NUM; i ++) {

                if (!(player->deckPlayer[i].isPlay) &&
                    player->deckPlayer[i].face == face) {
                    seq = i;
                    break;
                }
            }

            if (seq < 0) {
                isFind = 0;
                break;
            }

            comb.seqInDeck[index] = seq;
        }

        if (isFind) {
            addCandidate(candidates, count, comb, -1);
        }
    }
}

//Generate candidate action
int generateCandidates(Game *game, Player *player, CandidateAction candidates[]) {
    
    int count = 0;
    int i;

    //if lead the card
    bool leading;

    leading = (game->prePlayPlayer == game->curPlayer)? true : false;

    if (leading) {

        //The candidate action is from unplayed count in countPlan
        for (i = 0; i < player->countPlan; i ++) {

            if (!player->combPlan[i].isPlay) {
                addCandidate(candidates, &count, player->combPlan[i], i);
            }
        }
        return count;
    }

    //Straight
    if (game->combCur.combId == STRAIGHT) {

        //Candidate straight 
        addStraightCandidates(player, &game->combCur, candidates, &count);

        //Candidate bomb
        for (i = 0; i < player->countPlan; i ++) {

            if (!player->combPlan[i].isPlay &&
                player->combPlan[i].combId == BOMB) {

                addCandidate(candidates, &count, player->combPlan[i], i);
            }
        }
    }

    //Regular comb
    else {
        for (i = 0; i < player->countPlan; i ++) {
            Comb *comb = &player->combPlan[i];

            if (comb->isPlay) {
                continue;
            }

            if (comb->combId == BOMB) {
                if (game->combCur.combId == BOMB) {
                    if (comb->maxFace > game->combCur.maxFace) {

                        addCandidate(candidates, &count, *comb, i);
                    }
                }
                else {
                    addCandidate(candidates, &count, *comb, i);
                }
            }
            else if (comb->combId == game->combCur.combId &&
                     comb->maxFace > game->combCur.maxFace) {

                addCandidate(candidates, &count, *comb, i);
            }
        }
    }

    
    Comb passComb;
    memset(&passComb, 0, sizeof(passComb));
    addCandidate(candidates, &count, passComb, -1);
    

    return count;
}

//Write the winner comb into real player's state
void applyCandidate(Player *player, CandidateAction *candidate) {
    int i;

    //Pass
    if (player == NULL || candidate == NULL || candidate->isPass) {
        return;
    }

    //From combPlan
    if (candidate->planIndex >= 0) {

        if (candidate->planIndex >= player->countPlan) {
            return;
        }

        player->combPlan[candidate->planIndex].isPlay = true;
    }

    //update the comb
    for (i = 0; i < candidate->comb.cardNum; i ++) {

        int cardIndex = candidate->comb.seqInDeck[i];

        if (cardIndex >= 0 && cardIndex < PLAYER_CARD_NUM) {
            player->deckPlayer[cardIndex].isPlay = true;
        }
    }

    //Straight
    if (candidate->planIndex < 0) {
        cardPlan(player, PLAYER_CARD_NUM, CARD_FACE_RANGE);
    }
}

//When two candidate winNum is equal
//apply priority One -> Tow -> Three -> Straight -> Bomb
//Return if a is prefer than b
bool candidateBetterOnTie(CandidateAction *a, CandidateAction *b) {
    int priorityA;
    int priorityB;

    if (a == NULL || b == NULL) {
        return false;
    }

    priorityA = (a->isPass)? PASS_TIE_PRIORITY : a->comb.combId;
    priorityB = (b->isPass)? PASS_TIE_PRIORITY : b->comb.combId;

    if (priorityA != priorityB) {
        return priorityA < priorityB;
    }

    //Pass priority is samllest
    if (a->isPass) {
        return false;
    }

    if (a->comb.combId == STRAIGHT && a->comb.cardNum != b->comb.cardNum) {
        return a->comb.cardNum > b->comb.cardNum;
    }

    if (a->comb.maxFace != b->comb.maxFace) {
        return a->comb.maxFace < b->comb.maxFace;
    }

    return false;
}

//Update the real game
bool commitAction(Game *game, int actor, Comb action, bool leading) {

    if (leading) {
        game->combCur = action;
        game->prePlayPlayer = actor;
    }

    else if (action.maxFace != 0) {
        game->combCur = action;
        game->prePlayPlayer = actor;
    }

    if (isWin(&game->playersRecord[actor], PLAYER_CARD_NUM)) {
        game->winner = actor;
        game->isEnd = true;
    }

    if (!game->isEnd) {
        game->curPlayer = actor + 1;
        if (game->curPlayer == game->playerNum) {
            game->curPlayer = 0;
        }
    }

    return true;
}

//record the public info
//simple and create world
//simulate and record every candidates winNum
//compare and choose the best one
Comb choosePlayerDAction(Game *game) {
    PublicInfo info;
    Card unknown[CARD_ALL_NUM];
    CandidateAction candidates[MAX_CANDIDATE_ACTIONS];
    int wins[MAX_CANDIDATE_ACTIONS];
    int candidateCount;
    int unknownCount;
    int sample;
    int i;
    int best;
    bool leading;
    Player *me;

    me = &(game->playersRecord[game->curPlayer]);
    leading = (game->prePlayPlayer == game->curPlayer)? true : false;

    candidateCount = generateCandidates(game, me, candidates);

    //No available candidates, back to origin strategy
    if (candidateCount <= 0) {

        if (leading) {
            return playFirst(me, COMB_NUM);
        }

        return playSecond(me, game->combCur);
    }

    //Only one candidate
    if (candidateCount == 1) {
        applyCandidate(me, &candidates[0]);
        return candidates[0].comb;
    }

    memset(wins, 0, sizeof(wins));

    recordPublicInfo(game, &info);
    unknownCount = buildUnknownCards(game, &info, unknown);

    if (unknownCount <= 0) {
        if (leading) {
            return playFirst(me, COMB_NUM);
        }
        return playSecond(me, game->combCur);
    }

    //Strat Sampling and Simulation
    for (sample = 0; sample < PREDICTION_SAMPLE_COUNT; sample ++) {
        Game baseWorld;

        if (!(buildSampledWorld(game, &info, unknown, unknownCount, &baseWorld))) {
            if (leading) {
                return playFirst(me, COMB_NUM);
            }
            return playSecond(me, game->combCur);
        }

        for (i = 0; i < candidateCount; i ++) {

            //All candidate simulate the same world
            Game trialWorld = baseWorld;
            int winner = simulateAfterCandidate(&trialWorld, &candidates[i]);

            if (winner == PREDICTION_PLAYER_INDEX) {
                wins[i] ++;
            }
        }
    }

    //Assume the first candidate is the best, then compare
    best = 0;
    for (i = 1; i < candidateCount; i ++) {

        if (wins[i] > wins[best] ||
            (wins[i] == wins[best] &&
             candidateBetterOnTie(&candidates[i], &candidates[best]))) {
            best = i;
        }
    }

    //Apply to the real game
    applyCandidate(me, &candidates[best]);
    return candidates[best].comb;
}

//Force player_D to play the candidate
bool strategyStepForced(Game *game, CandidateAction *candidate, int *actorOut, Comb *actionOut) {
    int actor;
    bool leading;

    if (game == NULL || candidate == NULL ||
        actorOut == NULL || actionOut == NULL) {
        return false;
    }

    if (game->isEnd || game->playerNum <= 0 || game->playerNum > PLAYER_NUM) {
        return false;
    }

    actor = game->curPlayer;

    if (actor < 0 || actor >= game->playerNum) {
        return false;
    }

    leading = (game->prePlayPlayer == actor)? true : false;

    applyCandidate(&game->playersRecord[actor], candidate);
    commitAction(game, actor, candidate->comb, leading);

    //Output who play the action
    *actorOut = actor;

    //Output played comd
    *actionOut = candidate->comb;

    return true;
}

int simulateAfterCandidate(Game *state, CandidateAction *candidate) {
    int actor;
    Comb action;

    if (!strategyStepForced(state, candidate, &actor, &action)) {
        return -1;
    }

    while (!(state->isEnd)) {
        if (!strategyStep(state, false, &actor, &action)) {
            return -1;
        }
    }

    return state->winner;
}


//Take one complete game step.
//If allowPrediction is false, every player uses the original fixed-priority strategy
bool strategyStep(Game *game, bool allowPrediction, int *actorOut, Comb *actionOut) {
    int actor;
    bool leading;
    Comb action;

    if (game == NULL || actorOut == NULL || actionOut == NULL) {
        return false;
    }

    if (game->isEnd || game->playerNum <= 0 || game->playerNum > PLAYER_NUM) {
        return false;
    }

    actor = game->curPlayer;

    if (actor < 0 || actor >= game->playerNum) {
        return false;
    }

    leading = (game->prePlayPlayer == actor)? true : false;

    //Allow to predict
    if (allowPrediction && PLAYER_D_USE_PREDICTION &&
        actor == PREDICTION_PLAYER_INDEX) {

        action = choosePlayerDAction(game);
    }
    else if (leading) {
        action = playFirst(&game->playersRecord[actor], COMB_NUM);
    }
    else {
        action = playSecond(&game->playersRecord[actor], game->combCur);
    }

    commitAction(game, actor, action, leading);

    *actorOut = actor;
    *actionOut = action;
    return true;
}

//Take a whole game completly
int simulateGameInternal(Game *game, Player players[PLAYER_NUM], bool allowPrediction) {
    int i;
    int playerNum;
    int actor;
    Comb action;
    Game state;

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

    if (game->isEnd) {
        return game->winner;
    }

    state = *game;

    while (!state.isEnd) {
        if (!strategyStep(&state, allowPrediction, &actor, &action)) {
            return -1;
        }
    }

    for (i = 0; i < playerNum; i ++) {
        players[i] = state.playersRecord[i];
    }

    return state.winner;
}

//Run one game on a copy
int simulateGame(Game *game, Player players[PLAYER_NUM]) {
    return simulateGameInternal(game, players, true);
}

//Only return winner
int simulation(Game *game) {
    Player players[PLAYER_NUM];

    return simulateGame(game, players);
}

//Return the winner and the remaining card count of every player
int simulationWithResult(Game *game, int remaining[PLAYER_NUM]) {
    int i;
    int j;
    int winner;
    Player players[PLAYER_NUM];

    if (remaining == NULL) {
        return -1;
    }

    for (i = 0; i < PLAYER_NUM; i ++) {
        remaining[i] = -1;
    }

    winner = simulateGame(game, players);

    if (winner < 0) {
        return winner;
    }

    //Record remaining cards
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
