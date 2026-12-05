#include <stdlib.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "render.h"
#include "world.h"
#include "smartpuck.h"
#include "brain.h"

#define NB_LIVES 10
#define BOOST_FEED MAX_STEP // pas de +1 car on fait forcement 1 pas avant de manger (impossible de spawn sur un feed)
#define BOOST_STEP 1

/* BOOST_FEED vaut MAX_STEP et BOOST_STEP vaut 1 car on favorise les puck qui mangent a ceux qui marchent
 * on choisit que "1 feed 1 pas" est plus intelligent que "0 feed MAX_STEP pas"
 * car pour vivre le plus longtemps il faut manger, faire que des pas puis mourir n'est pas intelligent
 * ducoup on recompense un feed par AU MOINS autant de pas que peut faire un puck
 * un puck avec un repas de plus est toujours meilleur, quel que soit le nombre de pas
 *
 * ex: puck A -> 2 feed 2 pas    -> 2*BOOST_FEED + 1*BOOST_STEP   = 201 de fitness
 *     puck B -> 1 feed 44 pas  -> 1*BOOST_FEED + 44*BOOST_STEP = 144 de fitness
 *
 */

typedef struct {
    Brain b;
    double fitness;
} Sample;

double evaluation(SmartPuck* p) {
    return p->nfeed*BOOST_FEED + p->nstep*BOOST_STEP;
}

Sample episode(const Brain* b, int demo) {
    double total_fitness = 0;
    for (int i = 0; i < NB_LIVES; i++) {
        World w = init_world();
        SmartPuck p = smartpuck_spawn(&w);
        double sensors[NB_SENSORS];
        read_sensors(&w, &p, sensors);

        while (p.dead != 1 && p.nstep < MAX_STEP) {
            Move dir = brain_think(b, sensors);
            smartpuck_want_move(&w, &p, dir);
            read_sensors(&w, &p, sensors);
            if (demo) {
                draw_world(&w, &p);
                printf("up %.2f - down %.2f - left %.2f - right %.2f\nfeedX %.2f - feedY %.2f\n", sensors[SENSOR_UP], sensors[SENSOR_DOWN], sensors[SENSOR_LEFT], sensors[SENSOR_RIGHT], sensors[SENSOR_FEED_X], sensors[SENSOR_FEED_Y]);
                usleep(150000);
            }
        }

        total_fitness+=evaluation(&p);
    }

    Sample s = {*b, total_fitness/NB_LIVES};
    return s;
}


int main(void) {
    srand(time(NULL));
    Sample sample_max_fitness = {brain_random(), 0};
    double average = 0;
    for (int i = 0; i < 1000; i++) {
        Brain b = brain_random();
        Sample s = episode(&b, 0);
        printf("fitness n%d -> %.2f\n", i, s.fitness);
        if (s.fitness > sample_max_fitness.fitness) {
            sample_max_fitness.b = s.b;
            sample_max_fitness.fitness = s.fitness;
        }
        average+=s.fitness;
    }
    printf("max fitness du pool: %.2f\naverage fitness du pool: %.2f\n", sample_max_fitness.fitness, average/1000);
    usleep(1500000);
    //episode(sample_max_fitness.b, 1);
}
