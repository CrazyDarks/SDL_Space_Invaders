#include "bullet.h"

void bullets_init(Bullet bullets[], int max) {
    for (int i = 0; i < max; i++) {
        bullets[i].active = 0;
    }
}

void bullet_spawn(Bullet bullets[], int max, float x, float y) {
    for (int i = 0; i < max; i++) {
        if (!bullets[i].active) {
            bullets[i].x = x;
            bullets[i].y = y;
            bullets[i].width = 10.0f;
            bullets[i].height = 25.0f;
            bullets[i].speed = -600.0f;
            bullets[i].active = 1;
            break;
        }
    }
}

void bullets_update(Bullet bullets[], int max, float delta_time, int screen_height) {
    (void)screen_height;
    for (int i = 0; i < max; i++) {
        if (bullets[i].active) {
            bullets[i].y += bullets[i].speed * delta_time;
            if (bullets[i].y < -50.0f) {
                bullets[i].active = 0;
            }
        }
    }
}

void bullets_render(SDL_Renderer *renderer, Bullet bullets[], int max, SDL_Texture *texture) {
    for (int i = 0; i < max; i++) {
        if (bullets[i].active) {
            SDL_Rect rect = { (int)bullets[i].x, (int)bullets[i].y, (int)bullets[i].width, (int)bullets[i].height };
            if (texture) {
                SDL_RenderCopy(renderer, texture, NULL, &rect);
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
                SDL_RenderFillRect(renderer, &rect);
            }
        }
    }
}
