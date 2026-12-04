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

void smartpuck_want_move(World* w, SmartPuck* p, Move m) {
    int wanted_posX = p->posX;
    int wanted_posY = p->posY;
    TypeCase block;

    switch (m) {
        case HAUT:
            wanted_posY--;
            break;
        case BAS:
            wanted_posY++;
            break;
        case GAUCHE:
            wanted_posX--;
            break;
        case DROITE:
            wanted_posX++;
            break;
        default:
            break;
    }

    block = w->grid[wanted_posY][wanted_posX];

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
