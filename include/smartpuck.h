#ifndef SMARTPUCK_H
#define SMARTPUCK_H

#define MAX_ENERGY 40
#define START_ENERGY 30
#define REWARD_FEED 15
#define MAX_STEP 100

#include "world.h"

typedef struct {
    int posY;
    int posX;
    int nfeed;
    int nstep;
    int nenergy;
    int dead;
} SmartPuck;

typedef enum {
    HAUT,
    BAS,
    GAUCHE,
    DROITE,
    NB_MOVE
} Move;

SmartPuck smartpuck_spawn(World* w);
void smartpuck_want_move(World* w, SmartPuck* p, Move m);

#endif
