#include <math.h>
#include <stdlib.h>
#include "brain.h"
#include "smartpuck.h"


static double random_weight(void) {
    double r = (double) rand() / RAND_MAX;
    return r * 2 - 1; // [0, 1] -> [-1, 1]
}

Brain brain_random(void) {
    Brain b = { 0 };
    // fill hidden
    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        for (int j = 0; j < NB_SENSORS; j++) {
            b.w_hidden[i][j] = random_weight();
        }
    }

    // fill output
    for (int i = 0; i < NB_MOVE; i++) {
        for (int j = 0; j < NB_HIDDEN_NEURON; j++) {
            b.w_output[i][j] = random_weight();
        }
    }

    // fill biais
    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        b.biais_hidden[i] = random_weight();
    }
    for (int i = 0; i < NB_MOVE; i++) {
        b.biais_output[i] = random_weight();
    }

    return b;
}

Move brain_think(const Brain* b, const double sensors[NB_SENSORS]) {
    double hidden_neuron_value[NB_HIDDEN_NEURON];
    double output_neuron_value[NB_MOVE];

    // calcul hidden neuron value
    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        double value = b->biais_hidden[i];
        for (int j = 0; j < NB_SENSORS; j++) {
            value += b->w_hidden[i][j] * sensors[j];
        }
        hidden_neuron_value[i] = tanh(value);
    }

    // calcul output neuron value
    for (int i = 0; i < NB_MOVE; i++) {
        double value = b->biais_output[i];
        for (int j = 0; j < NB_HIDDEN_NEURON; j++) {
            value += b->w_output[i][j] * hidden_neuron_value[j];
        }
        output_neuron_value[i] = value;
    }

    double max_out_neuron_value = output_neuron_value[0];
    Move dir = 0;
    for (Move i = 0; i < NB_MOVE; i++) {
        if (max_out_neuron_value < output_neuron_value[i]) {
            max_out_neuron_value = output_neuron_value[i];
            dir = i;
        }
    }
    return dir;
}

static void mutation(double* w) {
    double r = (double) rand() / RAND_MAX;
    if (r <= MUTATION_RATE) {
        *w += random_weight() * MUTATION_STRENGTH; // [-1, 1] -> [-0.3, 0.3]
    }
}

void brain_mutation(Brain* b) {
    // fill hidden
    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        for (int j = 0; j < NB_SENSORS; j++) {
            mutation(&b->w_hidden[i][j]);
        }
    }

    // fill output
    for (int i = 0; i < NB_MOVE; i++) {
        for (int j = 0; j < NB_HIDDEN_NEURON; j++) {
            mutation(&b->w_output[i][j]);
        }
    }

    // fill biais
    for (int i = 0; i < NB_HIDDEN_NEURON; i++) {
        mutation(&b->biais_hidden[i]);
    }
    for (int i = 0; i < NB_MOVE; i++) {
        mutation(&b->biais_output[i]);
    }
}
