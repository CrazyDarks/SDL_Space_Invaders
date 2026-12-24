#include "enemy.h"
#include <stdlib.h>

void enemies_init(Enemy enemies[], int max) {
    for (int i = 0; i < max; i++) {
        enemies[i].active_enemy = 0;
        enemies[i].angle = 0.0;
    }
}

void enemies_spawn_swarm(Enemy enemies[], int max) {
    int cols = 15;
    int rows = 4;

    float enemy_width = 36.0f;
    float enemy_height = 36.0f;

    float start_x = 130.0f;
    float start_y = 50.0f;

    int count = 0;
    for (int r = 0; r < rows && count < max; r++) {
        for (int c = 0; c < cols && count < max; c++) {
            enemies[count].x = start_x + (c * enemy_width);
            enemies[count].y = start_y + (r * enemy_height);
            enemies[count].width = enemy_width;
            enemies[count].height = enemy_height;
            enemies[count].health_enemy = 1;
            enemies[count].active_enemy = 1;
            enemies[count].angle = 0.0;

            // РОЗПОДІЛ ТИПІВ ЗА ПОЗИЦІЯМИ (суцільний корпус з кутами, бортами та пушками спереду):
            if (r == 0 && c == 0) {
                enemies[count].enemy_type = 1; // Лівий верхній кут (┌)
                enemies[count].angle = 0.0;
            }
            else if (r == 0 && c == cols - 1) {
                enemies[count].enemy_type = 1; // Правий верхній кут (┐)
                enemies[count].angle = 90.0;
            }
            else if (r == rows - 1 && c == cols - 1) {
                enemies[count].enemy_type = 1; // Правий нижній кут (┘)
                enemies[count].angle = 180.0;
            }
            else if (r == rows - 1 && c == 0) {
                enemies[count].enemy_type = 1; // Лівий нижній кут (└)
                enemies[count].angle = 270.0;
            }
            else if (r == 0) {
                enemies[count].enemy_type = 3; // Верхній борт
                enemies[count].angle = 0.0;
            }
            else if (c == cols - 1) {
                enemies[count].enemy_type = 3; // Правий борт
                enemies[count].angle = 90.0;
            }
            else if (c == 0) {
                enemies[count].enemy_type = 3; // Лівий борт
                enemies[count].angle = 270.0;
            }
            else if (r == rows - 1) {
                if (c % 2 == 0) {
                    enemies[count].enemy_type = 2; // Пушки на передньому краї (через 1 блок)
                    enemies[count].angle = 0.0;
                } else {
                    enemies[count].enemy_type = 3; // Нижній борт між пушками
                    enemies[count].angle = 180.0;
                }
            }
            else {
                enemies[count].enemy_type = 0; // Внутрішні плити броні
            }


            if (enemies[count].enemy_type == 2) {
                enemies[count].health_enemy = 2; // Пушки міцніші
            }

            count++;
        }
    }
}

void enemies_update(Enemy enemies[], int max, float delta_time, int screen_width, float *swarm_dir, float speed_x, float step_down) {
    float dx = (*swarm_dir) * speed_x * delta_time;
    int hit_edge = 0;

    for (int i = 0; i < max; i++) {
        if (enemies[i].active_enemy) {
            enemies[i].x += dx;
            if ((*swarm_dir < 0.0f && enemies[i].x <= 10.0f) ||
                (*swarm_dir > 0.0f && enemies[i].x + enemies[i].width >= (float)screen_width - 10.0f)) {
                hit_edge = 1;
            }
        }
    }

    if (hit_edge) {
        *swarm_dir = -(*swarm_dir);
        for (int i = 0; i < max; i++) {
            if (enemies[i].active_enemy) {
                enemies[i].y += step_down;
            }
        }
    }
}

void enemies_try_shoot(Enemy enemies[], int max, Bullet bullets[], int max_bullets, float delta_time, float *shoot_timer, float shoot_interval) {
    *shoot_timer += delta_time;
    if (*shoot_timer < shoot_interval) {
        return;
    }
    *shoot_timer = 0.0f;

    int shooters[MAX_ENEMIES];
    int shooter_count = 0;

    for (int i = 0; i < max && shooter_count < MAX_ENEMIES; i++) {
        if (enemies[i].active_enemy && enemies[i].enemy_type == 2) {
            shooters[shooter_count++] = i;
        }
    }

    if (shooter_count == 0) {
        for (int i = 0; i < max && shooter_count < MAX_ENEMIES; i++) {
            if (enemies[i].active_enemy) {
                shooters[shooter_count++] = i;
            }
        }
    }

    if (shooter_count > 0) {
        int idx = shooters[rand() % shooter_count];
        float spawn_x = enemies[idx].x + enemies[idx].width / 2.0f - 7.0f;
        float spawn_y = enemies[idx].y + enemies[idx].height;
        bullet_spawn_enemy(bullets, max_bullets, spawn_x, spawn_y, 320.0f);
    }
}

int enemies_count_active(Enemy enemies[], int max) {
    int count = 0;
    for (int i = 0; i < max; i++) {
        if (enemies[i].active_enemy) {
            count++;
        }
    }
    return count;
}

int enemies_reached_player(Enemy enemies[], int max, float player_y) {
    for (int i = 0; i < max; i++) {
        if (enemies[i].active_enemy && enemies[i].y + enemies[i].height >= player_y) {
            return 1;
        }
    }
    return 0;
}

void enemies_render(SDL_Renderer *renderer, Enemy enemies[], int max, SDL_Texture *textures[]) {
    for (int i = 0; i < max; i++) {
        if (enemies[i].active_enemy) {
            SDL_Rect rect = { (int)enemies[i].x, (int)enemies[i].y, (int)enemies[i].width, (int)enemies[i].height };
            int type = enemies[i].enemy_type;

            if (textures && textures[type]) {
                if (enemies[i].angle != 0.0) {
                    SDL_RenderCopyEx(renderer, textures[type], NULL, &rect, enemies[i].angle, NULL, SDL_FLIP_NONE);
                } else {
                    SDL_RenderCopy(renderer, textures[type], NULL, &rect);
                }
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}
