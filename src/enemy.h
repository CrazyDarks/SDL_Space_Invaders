#ifndef ENEMY_H
#define ENEMY_H

#include <SDL2/SDL.h>

#define MAX_ENEMIES 100

typedef struct {
    float x, y;
    float width, height;
    int health_enemy;
    int active_enemy;
    int enemy_type;
    double angle;
} Enemy;

void enemies_init(Enemy enemies[], int max);
void enemies_spawn_swarm(Enemy enemies[], int max);
void enemies_update(Enemy enemies[], int max, float delta_time);
void enemies_render(SDL_Renderer *renderer, Enemy enemies[], int max, SDL_Texture *textures[]);

#endif
