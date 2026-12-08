#ifndef RENDER_BRAIN_H
#define RENDER_BRAIN_H

#include "brain.h"

void brain_window(void);
void draw_brain(const Brain* b, const BrainNeuronValues* bnv, const double sensors[NB_SENSORS]);
int brain_window_should_close(void);
void brain_window_close(void);

#endif
