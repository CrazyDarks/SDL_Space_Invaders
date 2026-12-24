#include "enemy.h"

void enemies_init(Enemy enemies[], int max) {
    for (int i = 0; i < max; i++) {
        enemies[i].active_enemy = 0;
        enemies[i].angle = 0.0;
    }
}

void enemies_spawn_swarm(Enemy enemies[], int max) {
    int cols = 19;
    int rows = 4; // Збільшуємо до 4 рядів, щоб помістити і пушки, і звичайні блоки, і кути

    float enemy_width = 40.0f;
    float enemy_height = 40.0f;

    float start_x = 20.0f;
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


            count++;
        }
    }
}

void enemies_update(Enemy enemies[], int max, float delta_time) {
    (void)delta_time;
    for (int i = 0; i < max; i++) {
        if (enemies[i].active_enemy) {
            // Рух ворогів (за потреби)
        }
    }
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
