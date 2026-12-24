#ifndef BULLET_H
#define BULLET_H

#include <SDL2/SDL.h>

#define MAX_BULLETS 100

typedef struct {
    float x, y;
    float width, height;
    float speed;
    int active;
    int is_enemy;
    int is_rocket;
    int damage;
} Bullet;

void bullets_init(Bullet bullets[], int max);
void bullet_spawn(Bullet bullets[], int max, float x, float y);
void bullet_spawn_rocket(Bullet bullets[], int max, float x, float y);
void bullet_spawn_enemy(Bullet bullets[], int max, float x, float y, float speed);
void bullets_update(Bullet bullets[], int max, float delta_time, int screen_height);
void bullets_render(SDL_Renderer *renderer, Bullet bullets[], int max, SDL_Texture *laser_texture, SDL_Texture *rocket_texture);

#endif
