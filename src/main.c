#include <_stdlib.h>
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

#define POP_SIZE 100
#define NB_ELITE 10
#define NB_GEN 100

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

double evaluation(const SmartPuck* p) {
    return p->nfeed*BOOST_FEED + p->nstep*BOOST_STEP;
}

Sample episode(const Brain* b, int demo) {
    double total_fitness = 0;
    for (int i = 0; i < NB_LIVES; i++) {
        World w = init_world();
        SmartPuck p = smartpuck_spawn(&w);
        double sensors[NB_SENSORS];
        read_sensors(&w, &p, sensors);

        int max_step_custom = MAX_STEP;
        if (demo) {max_step_custom = 5000;}
        while (p.dead != 1 && p.nstep < max_step_custom) {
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

int comparaison(const void* sample_puckA, const void* sample_puckB) {
    double fitnessA = ((const Sample*) sample_puckA)->fitness;
    double fitnessB = ((const Sample*) sample_puckB)->fitness;

    if (fitnessA == fitnessB) {
        return 0;
    }
    else if (fitnessA > fitnessB) {
        return -1;
    }
    return 1;
}

void dashboard(int gen, Sample* population) {
    double max_fitness = population[0].fitness;
    double average_fitness = 0;
    for (int i = 0; i < POP_SIZE; i++) {
        average_fitness+=population[i].fitness;
    }
    average_fitness = average_fitness / POP_SIZE;
    printf("generation %d:\n\tmax fitness -> %.2f\n\taverage fitness -> %.2f\n", gen, max_fitness, average_fitness);

}

int main(void) {
    srand(time(NULL));

    Sample population[POP_SIZE] = { 0 };
    for (int i = 0; i < POP_SIZE; i++) {
        Sample s_random = {brain_random(), 0};
        population[i] = s_random;
    }

    for (int i = 0; i < NB_GEN; i++) {
        for (int j = 0; j < POP_SIZE; j++) {
            Sample s = episode(&population[j].b, 0);
            population[j] = s;
        }

        // only keep the best
        qsort(population, POP_SIZE, sizeof(Sample), comparaison);

        // mutation with all others
        for (int k = NB_ELITE; k < POP_SIZE; k++) {
            Brain be = population[k % NB_ELITE].b;
            brain_mutation(&be);
            population[k].b = be;
        }
        dashboard(i, population);
    }

    usleep(150000);
    episode(&population[0].b, 1);

    // Sample sample_max_fitness = {brain_random(), 0};
    // double average = 0;
    // for (int i = 0; i < 1000; i++) {
    //     Brain b = brain_random();
    //     Sample s = episode(&b, 0);
    //     printf("fitness n%d -> %.2f\n", i, s.fitness);
    //     if (s.fitness > sample_max_fitness.fitness) {
    //         sample_max_fitness.b = s.b;
    //         sample_max_fitness.fitness = s.fitness;
    //     }
    //     average+=s.fitness;
    // }
    // printf("max fitness du pool: %.2f\naverage fitness du pool: %.2f\n", sample_max_fitness.fitness, average/1000);
    // usleep(1500000);
    // //episode(sample_max_fitness.b, 1);
}
