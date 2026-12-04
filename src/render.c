#include <stdlib.h>
#include <stdio.h>
#include "render.h"
#include "smartpuck.h"
#include "world.h"


void draw_typecase(TypeCase t) {
    switch (t) {
        case VOID:
            printf("  ");
            break;
        case ROCK:
            printf("* ");
            break;
        case FEED:
            printf("o ");
            break;
        case TRAP:
            printf("x ");
            break;
    }
}

void draw_world(const World* w, const SmartPuck* p) {
    printf("\033[2J\033[H");
    for (int i = 0; i < WORLD_Y_MAX; i++) {
        for (int j = 0; j < WORLD_X_MAX; j++) {
            if (i == p->posY && j == p->posX) {
                printf("N ");
            }
            else {
                draw_typecase(w->grid[i][j]);
            }
        }
        printf("\n");
    }
    printf("step %d\nenergy %d\nfeed %d\n", p->nstep, p->nenergy, p->nfeed);
}
