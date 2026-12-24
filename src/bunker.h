#ifndef BUNKER_H
#define BUNKER_H

#include <SDL2/SDL.h>

#define MAX_BUNKER_BLOCKS 64

typedef struct {
    float x, y;
    float width, height;
    int health;
    int max_health;
    int active;
} BunkerBlock;

void bunkers_init(BunkerBlock blocks[], int max);
void bunkers_spawn(BunkerBlock blocks[], int max, int screen_width, float base_y);
void bunkers_render(SDL_Renderer *renderer, BunkerBlock blocks[], int max);

#endif
