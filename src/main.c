#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "render.h"
#include "world.h"
#include "smartpuck.h"
#include "brain.h"


int main(void) {
    srand(time(NULL));
    Brain b = brain_random();

    World w = init_world();
    SmartPuck p = smartpuck_spawn(&w);
    double sensors[NB_SENSORS];
    read_sensors(&w, &p, sensors);

    while (p.dead != 1 && p.nstep < MAX_STEP) {
        Move dir = brain_think(&b, sensors);
        smartpuck_want_move(&w, &p, dir);
        read_sensors(&w, &p, sensors);
        draw_world(&w, &p);
        printf("up %.2f - down %.2f - left %.2f - right %.2f\nfeedX %.2f feedY %.2f\n", sensors[SENSOR_UP], sensors[SENSOR_DOWN], sensors[SENSOR_LEFT], sensors[SENSOR_RIGHT], sensors[SENSOR_FEED_X], sensors[SENSOR_FEED_Y]);
        usleep(150000);
    }
}
