#ifndef BULLET_H
#define BULLET_H

#include <SDL2/SDL.h>

#define MAX_BULLETS 100

typedef struct {
    float x, y;
    float width, height;
    float speed;
    int active;
} Bullet;

void bullets_init(Bullet bullets[], int max);
void bullet_spawn(Bullet bullets[], int max, float x, float y);
void bullets_update(Bullet bullets[], int max, float delta_time, int screen_height);
void bullets_render(SDL_Renderer *renderer, Bullet bullets[], int max, SDL_Texture *texture);

#endif
