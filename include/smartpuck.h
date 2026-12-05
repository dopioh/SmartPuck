#ifndef SMARTPUCK_H
#define SMARTPUCK_H

#define START_ENERGY 30
#define REWARD_FEED 15
#define MAX_ENERGY 50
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

typedef enum {
    SENSOR_UP,
    SENSOR_DOWN,
    SENSOR_LEFT,
    SENSOR_RIGHT,

    SENSOR_FEED_Y,
    SENSOR_FEED_X,

    NB_SENSORS
} Sensors;

SmartPuck smartpuck_spawn(World* w);
void smartpuck_want_move(World* w, SmartPuck* p, Move m);
void wanted_position(int* wanted_posY, int* wanted_posX, Move dir);
void read_sensors(const World* w, const SmartPuck* p, double sensors[NB_SENSORS]);

#endif
