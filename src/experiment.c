#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "player.h"
#include "game.h"
#include "strategy.h"
#include "experiment.h"

#define SEED_START 0
#define SEED_END 999

//use as average
#define GAME_COUNT (SEED_END - SEED_START + 1)

#define RESULT_ORIGIN_FILE "data/resultOrigin.csv"
#define RESULT_STAT_FILE "data/resultStatistical.csv"

//Write player's deck 
void writeHand(FILE *file, Player *player) {
    int i;

    for (i = 0; i < PLAYER_CARD_NUM; i ++) {

        if (i > 0) {
            fprintf(file, "|");
        }

        if (player->deckPlayer[i].face == 10) {
            fprintf(file, "10.%d", player->deckPlayer[i].suit);
        }
        else {
            fprintf(file, "%c.%d",
                    showFace(player->deckPlayer[i].face),
                    player->deckPlayer[i].suit);
        }
    }
}

// Hand score is the sum of card face values (A=1, ..., K=13).
int getHandScore(const Player *player) {
    int i;
    int score = 0;

    for (i = 0; i < PLAYER_CARD_NUM; i ++) {
        score += player->deckPlayer[i].face;
    }

    return score;
}

void writeSeedList(FILE *file, const int seeds[], int seedCount) {
    int i;

    for (i = 0; i < seedCount; i ++) {
        if (i > 0) {
            fprintf(file, "|");
        }
        fprintf(file, "%d", seeds[i]);
    }
}

int runExperiment(void) {
    FILE *origin;
    FILE *stat;
    Game game;
    Player *gamePlayers[PLAYER_NUM];
    int i;
    int seed;
    int winner;
    int remaining[PLAYER_NUM];
    int wins[PLAYER_NUM] = {0};
    long remainingSum[PLAYER_NUM] = {0};
    int playerPriority[5] = {BOMB, STRAIGHT, THREE, TWO, ONE};

    //statistic the hand deck quality 
    int scores[PLAYER_NUM];
    int isHighestScore;
    int isLowestScore;
    int highestScoreGames = 0;
    int highestScoreWins = 0;
    int lowestScoreGames = 0;
    int lowestScoreWins = 0;
    int highestSeeds[GAME_COUNT];
    int lowestSeeds[GAME_COUNT];
    int highestSeedCount = 0;
    int lowestSeedCount = 0;
    int predictionPlayer = PREDICTION_PLAYER_INDEX;

    origin = fopen(RESULT_ORIGIN_FILE, "w");

    if (origin == NULL) {
        printf("Cannot open %s\n", RESULT_ORIGIN_FILE);
        return -1;
    }

    //Write header
    fprintf(origin, "Seed");

    for (i = 0; i < PLAYER_NUM; i ++) {
        fprintf(origin, ",Player_%c_Deck", (char)('A' + i));
    }

    fprintf(origin, ",Winner");

    for (i = 0; i < PLAYER_NUM; i ++) {
        fprintf(origin, ",Player_%c_Remaining", (char)('A' + i));
    }

    fprintf(origin, "\n");


    //Fix Seed
    for (seed = SEED_START; seed <= SEED_END; seed ++) {

        //Init game
        memset(&game, 0, sizeof(game));

        game.playerNum = PLAYER_NUM;
        game.curPlayer = 0;
        game.prePlayPlayer = 0;
        game.winner = -1;
        game.isEnd = false;

        for (i = 0; i < PLAYER_NUM; i ++) {
            gamePlayers[i] = &game.playersRecord[i];
        }

        srand(seed);
        createDeck(deck);
        randomDeck(deck, CARD_ALL_NUM);

        dealCards(gamePlayers, deck, PLAYER_NUM, PLAYER_CARD_NUM, CARD_ALL_NUM);
        sortPlayerDeck(gamePlayers, PLAYER_NUM, PLAYER_CARD_NUM);

        for (i = 0; i < PLAYER_NUM; i ++) {
            cardPlan(gamePlayers[i], PLAYER_CARD_NUM, CARD_FACE_RANGE);
        }

        for (i = 0; i < PLAYER_NUM; i ++) {
            createPlayerTrend(gamePlayers[i], false, true, playerPriority);
        }

        //Score all initial hands and compare the prediction player with others.
        for (i = 0; i < PLAYER_NUM; i ++) {
            scores[i] = getHandScore(gamePlayers[i]);
        }

        //Ties with the highest/lowest score are counted as highest/lowest.
        isHighestScore = 1;
        isLowestScore = 1;

        //Compare the score
        for (i = 0; i < PLAYER_NUM; i ++) {
            if (i == predictionPlayer) {
                continue;
            }

            if (scores[predictionPlayer] < scores[i]) {
                isHighestScore = 0;
            }

            if (scores[predictionPlayer] > scores[i]) {
                isLowestScore = 0;
            }
        }

        //Simulate and output result
        winner = simulationWithResult(&game, remaining);

        if (winner < 0 || winner >= PLAYER_NUM) {
            printf("Simulation failed at seed %d\n", seed);
            fclose(origin);
            return -1;
        }

        //record every game's winner
        wins[winner] ++;

        if (isHighestScore) {
            highestScoreGames ++;
            if (winner == predictionPlayer) {
                highestScoreWins ++;
            }
            highestSeeds[highestSeedCount ++] = seed;
        }

        if (isLowestScore) {
            lowestScoreGames ++;
            if (winner == predictionPlayer) {
                lowestScoreWins ++;
            }
            lowestSeeds[lowestSeedCount ++] = seed;
        }

        for (i = 0; i < PLAYER_NUM; i ++) {
            remainingSum[i] += remaining[i];
        }

        //Write seed
        fprintf(origin, "%d", seed);

        //Write every player's deck
        for (i = 0; i < PLAYER_NUM; i ++) {
            fprintf(origin, ",");
            writeHand(origin, gamePlayers[i]);
        }

        //Write winner
        fprintf(origin, ",Player_%c", (char)('A' + winner));

        //Write every player's remain cardNum
        for (i = 0; i < PLAYER_NUM; i ++) {
            fprintf(origin, ",%d", remaining[i]);
        }

        fprintf(origin, "\n");
    }

    fclose(origin);

    stat = fopen(RESULT_STAT_FILE, "w");

    if (stat == NULL) {
        printf("Cannot open %s\n", RESULT_STAT_FILE);
        return -1;
    }

    //Write header
    fprintf(stat, "Player,Wins,AverageRemaining\n");

    //Write statistic information
    //Total Win times, Average remaining cards
    for (i = 0; i < PLAYER_NUM; i ++) {
        fprintf(stat, "Player_%c,%d,%.2f\n",
                (char)('A' + i),
                wins[i],
                (double)remainingSum[i] / GAME_COUNT);
    }

    //Hand-score statistics for the prediction player.
    fprintf(stat, "Player_%c_HandScoreHighestGames,%d\n",
            (char)('A' + predictionPlayer), highestScoreGames);
    fprintf(stat, "Player_%c_HandScoreHighestWins,%d\n",
            (char)('A' + predictionPlayer), highestScoreWins);
    fprintf(stat, "Player_%c_HandScoreLowestGames,%d\n",
            (char)('A' + predictionPlayer), lowestScoreGames);
    fprintf(stat, "Player_%c_HandScoreLowestWins,%d\n",
            (char)('A' + predictionPlayer), lowestScoreWins);

    fprintf(stat, "Player_%c_HandScoreHighestSeeds,",
            (char)('A' + predictionPlayer));
    writeSeedList(stat, highestSeeds, highestSeedCount);
    fprintf(stat, "\n");

    fprintf(stat, "Player_%c_HandScoreLowestSeeds,",
            (char)('A' + predictionPlayer));
    writeSeedList(stat, lowestSeeds, lowestSeedCount);
    fprintf(stat, "\n");

    fclose(stat);

    printf("Experiment finished: %d games.\n", GAME_COUNT);
    printf("Origin data: %s\n", RESULT_ORIGIN_FILE);
    printf("Statistics: %s\n", RESULT_STAT_FILE);

    return 0;
}