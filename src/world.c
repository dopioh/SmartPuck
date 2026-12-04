#include <stdlib.h>
#include "world.h"


World init_world(void) {
    World w = {0};

    // init rock, feed, trap
    for (int i = 0; i < WORLD_Y_MAX; i++) {
        for (int j = 0; j < WORLD_X_MAX; j++) {
            if (i == 0 || j == 0 || i == WORLD_Y_MAX - 1 || j == WORLD_X_MAX - 1) {
                w.grid[i][j] = ROCK;
            }
        }
    }

    // spawn feed
    int nb_feed_spawn = 0;
    while (nb_feed_spawn < NB_FEED) {
        int x = rand() % (WORLD_X_MAX - 2) + 1;
        int y = rand() % (WORLD_Y_MAX - 2) + 1;

        if (w.grid[y][x] == VOID) {
            w.grid[y][x] = FEED;
            nb_feed_spawn++;
        }
    }

    // spawn trap
    int nb_trap_spawn = 0;
    while (nb_trap_spawn < NB_TRAP) {
        int x = rand() % (WORLD_X_MAX - 2) + 1;
        int y = rand() % (WORLD_Y_MAX - 2) + 1;

        if (w.grid[y][x] == VOID) {
            w.grid[y][x] = TRAP;
            nb_trap_spawn++;
        }
    }
    return w;
}

void respawn_feed(World* w, int posY, int posX) {
    int spawned_feed = 0;
    int x = 0, y = 0;
    while (spawned_feed != 1) {
        x = rand() % (WORLD_X_MAX - 2) + 1;
        y = rand() % (WORLD_Y_MAX - 2) + 1;

        if (w->grid[y][x] == VOID && (posY != y || posX != x)) {
            w->grid[y][x] = FEED;
            spawned_feed = 1;
        }
    }
}

int eating_feed(World* w, int posY, int posX) {
    if (w->grid[posY][posX] == FEED) {
        w->grid[posY][posX] = VOID;
        respawn_feed(w, posY, posX);
        return 0;
    }
    else {
        return 1;
    }
}
