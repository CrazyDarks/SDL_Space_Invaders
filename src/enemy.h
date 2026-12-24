#ifndef ENEMY_H
#define ENEMY_H

#include <SDL2/SDL.h>
#include "bullet.h"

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
void enemies_update(Enemy enemies[], int max, float delta_time, int screen_width, float *swarm_dir, float speed_x, float step_down);
void enemies_try_shoot(Enemy enemies[], int max, Bullet bullets[], int max_bullets, float delta_time, float *shoot_timer, float shoot_interval);
int enemies_count_active(Enemy enemies[], int max);
int enemies_reached_player(Enemy enemies[], int max, float player_y);
void enemies_render(SDL_Renderer *renderer, Enemy enemies[], int max, SDL_Texture *textures[]);

#endif
