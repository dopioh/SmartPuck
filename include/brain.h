#ifndef BRAIN_H
#define BRAIN_H

#include "smartpuck.h"

#define NB_HIDDEN_NEURON 8

typedef struct {
    double w_hidden[NB_HIDDEN_NEURON][NB_SENSORS];
    double w_output[NB_MOVE][NB_HIDDEN_NEURON];
    double biais_hidden[NB_HIDDEN_NEURON];
    double biais_output[NB_MOVE];
} Brain;

Brain brain_random(void);
Move brain_think(const Brain* b, const double sensors[NB_SENSORS]); // todo verif si faut mettre des const autre part

#endif
