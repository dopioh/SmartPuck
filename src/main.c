#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "render.h"
#include "world.h"
#include "smartpuck.h"

int main(void) {
    srand(time(NULL));
    World w = init_world();

    for (int i = 0; i < 1; i++) {
        SmartPuck p = smartpuck_spawn(&w);
        while (p.dead != 1 && p.nstep < MAX_STEP) {
            Move dir = rand() % NB_MOVE;
            smartpuck_want_move(&w, &p, dir);
            draw_world(&w, &p);
            usleep(150000);
        }
    }
}
