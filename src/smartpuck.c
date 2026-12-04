#include <stdlib.h>

#include "smartpuck.h"
#include "world.h"


SmartPuck smartpuck_spawn(World* w) {
    int puck_posX = 0;
    int puck_posY = 0;
    while (w->grid[puck_posY][puck_posX] != VOID) {
        puck_posX = rand() % (WORLD_X_MAX - 2) + 1;
        puck_posY = rand() % (WORLD_Y_MAX - 2) + 1;
    }

    SmartPuck p = { puck_posY, puck_posX, 0, 0, START_ENERGY, 0};
    return p;
}

void wanted_position(int* wanted_posY, int* wanted_posX, Move dir) {
    switch (dir) {
        case HAUT:
            *wanted_posY = *wanted_posY - 1;
            break;
        case BAS:
            *wanted_posY = *wanted_posY + 1;
            break;
        case GAUCHE:
            *wanted_posX = *wanted_posX - 1;
            break;
        case DROITE:
            *wanted_posX = *wanted_posX + 1;
            break;
        default:
            break;
    }
}

void smartpuck_want_move(World* w, SmartPuck* p, Move m) {
    int wanted_posX = p->posX;
    int wanted_posY = p->posY;
    wanted_position(&wanted_posY, &wanted_posX, m);

    TypeCase block = w->grid[wanted_posY][wanted_posX];

    if (p->dead != 1) {
        p->nstep++;
        p->nenergy--;
        if (block != ROCK) {
            p->posX = wanted_posX;
            p->posY = wanted_posY;
        }

        if (block == TRAP) {
            p->nenergy = 0;
        }
        else if (block == FEED) {
            p->nenergy += REWARD_FEED;
            p->nfeed++;
            if (p->nenergy > MAX_ENERGY) {
                p->nenergy = MAX_ENERGY;
            }
            eating_feed(w, p->posY, p->posX);
        }
    }

    if (p->nenergy <= 0) {
        p->nenergy = 0;
        p->dead = 1;
    }
}

void read_sensors(const World* w, const SmartPuck* p, double sensors[NB_SENSORS]) {
    for (Move i = 0; i < NB_MOVE; i++) {
        int pos_adjacentY = p->posY;
        int pos_adjacentX = p->posX;

        wanted_position(&pos_adjacentY, &pos_adjacentX, i);
        TypeCase block = w->grid[pos_adjacentY][pos_adjacentX];
        if (block == ROCK || block == TRAP) {
            sensors[i] = 1.0;
        }
        else {
            sensors[i] = 0.0;
        }
    }

    // find the nearest feed
    int minimal_distance = -1;
    int nearfeed_posY = -1;
    int nearfeed_posX = -1;
    for (int i = 0; i < WORLD_Y_MAX; i++) {
        for (int j = 0; j < WORLD_X_MAX; j++) {
            TypeCase block = w->grid[i][j];
            if (block == FEED) {
                int distance = abs(j - p->posX) + abs(i - p->posY);
                if (minimal_distance == -1) {
                    minimal_distance = distance;
                    nearfeed_posY = i;
                    nearfeed_posX = j;
                }
                else if (minimal_distance > distance) {
                    minimal_distance = distance;
                    nearfeed_posY = i;
                    nearfeed_posX = j;
                }
            }
        }
    }

    if (nearfeed_posY == -1 || nearfeed_posX == -1) {
        sensors[SENSOR_FEED_X] = 0.0;
        sensors[SENSOR_FEED_Y] = 0.0;
    }
    else {
        double dx = (double) (nearfeed_posX - p->posX) / WORLD_X_MAX;
        double dy = (double) (nearfeed_posY - p->posY) / WORLD_Y_MAX;
        sensors[SENSOR_FEED_X] = dx;
        sensors[SENSOR_FEED_Y] = dy;
    }


}
