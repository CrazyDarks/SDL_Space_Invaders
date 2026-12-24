#include "enemy.h"

void enemies_init(Enemy enemies[], int max) {
    for (int i = 0; i < max; i++) {
        enemies[i].active_enemy = 0;
    }
}

void enemies_spawn_swarm(Enemy enemies[], int max) {
    int cols = 10;
    int rows = 4; // Збільшуємо до 4 рядів, щоб помістити і пушки, і звичайні блоки, і кути

    float enemy_width = 40.0f;
    float enemy_height = 40.0f;

    float start_x = 200.0f;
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

            // РОЗПОДІЛ ТИПІВ ЗА ПОЗИЦІЯМИ:
            // Тип 2: Пушки (на самому верху, ряд 0)
            if (r == 0) {
                enemies[count].enemy_type = 2; // cannon.png
            }
            // Кути рою (можна розставити по кутах сітки з урахуванням повороту через SDL_RenderCopyEx якщо треба)
            else if ((r == 0 || r == rows - 1) && (c == 0 || c == cols - 1)) {
                enemies[count].enemy_type = 1; // 90.png
            }
            else {
                // Усі решта — звичайні блоки (180.png)
                enemies[count].enemy_type = 0; // 180.png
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
                // Якщо це кут (тип 1), можемо використати SDL_RenderCopyEx для повороту залежно від кута (лівий/правий верхній/нижній)
                if (type == 1) {
                    double angle = 0.0;
                    SDL_RendererFlip flip = SDL_FLIP_NONE;
                    
                    // Приклад: розгортаємо залежно від положення в сітці
                    if (rect.x > 400 && rect.y > 100) {
                        angle = 90.0; // чи інший кут повороту
                    }
                    SDL_RenderCopyEx(renderer, textures[type], NULL, &rect, angle, NULL, flip);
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
