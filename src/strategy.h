#ifndef STRATEGY_H
#define STRATEGY_H

#include "game.h"


//Source switch for the sampling-based decision.
//1: player D uses prediction + sampled simulations.
//0: all players use the original fixed-priority strategy.
#ifndef PLAYER_D_USE_PREDICTION
#define PLAYER_D_USE_PREDICTION 0
#endif

#ifndef PREDICTION_SAMPLE_COUNT
#define PREDICTION_SAMPLE_COUNT 30
#endif

//Player D is the last seat in a four-player game
#define PREDICTION_PLAYER_INDEX 3

//Public information visible to every player
typedef struct {
    int remainingFace[CARD_FACE_RANGE];   //all unplayed cards of every face
    int playedFace[CARD_FACE_RANGE];      //all public played cards of each face
    int remainingPlayer[PLAYER_NUM];      //number of unplayed cards of each player
} PublicInfo;

extern void recordPublicInfo(Game *game, PublicInfo *info);
extern bool strategyStep(Game *game, bool allowPrediction, int *actor, Comb *action);
extern int simulation(Game *game);
extern int simulationWithResult(Game *game, int remaining[PLAYER_NUM]);

#endif
