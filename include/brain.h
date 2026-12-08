#ifndef BRAIN_H
#define BRAIN_H

#include "smartpuck.h"

#define NB_HIDDEN_NEURON 8

#define MUTATION_RATE 0.1
#define MUTATION_STRENGTH 0.3

typedef struct {
    double w_hidden[NB_HIDDEN_NEURON][NB_SENSORS];
    double w_output[NB_MOVE][NB_HIDDEN_NEURON];
    double biais_hidden[NB_HIDDEN_NEURON];
    double biais_output[NB_MOVE];
} Brain;

typedef struct {
    double hidden_neuron_value[NB_HIDDEN_NEURON];
    double output_neuron_value[NB_MOVE];
} BrainNeuronValues;

Brain brain_random(void);
Move brain_think(const Brain* b, BrainNeuronValues* bnv, const double sensors[NB_SENSORS]); // todo verif si faut mettre des const autre part
void brain_mutation(Brain* b);
#endif
