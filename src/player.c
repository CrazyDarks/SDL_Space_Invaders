#include "player.h"

void player_init(Player *player, float x, float y) {
    player->x = x;
    player->y = y;
    player->width = 50.0f;
    player->height = 50.0f;
    player->speed = 400.0f;
    player->lives = 3;
    player->score = 0;
    player->hit_timer = 0.0f;
}

void player_update(Player *player, float delta_time, const Uint8 *key_state, int screen_width) {
    if (player->hit_timer > 0.0f) {
        player->hit_timer -= delta_time;
        if (player->hit_timer < 0.0f) {
            player->hit_timer = 0.0f;
        }
    }

    if (key_state[SDL_SCANCODE_A] || key_state[SDL_SCANCODE_LEFT]) {
        player->x -= player->speed * delta_time;
    }
    if (key_state[SDL_SCANCODE_D] || key_state[SDL_SCANCODE_RIGHT]) {
        player->x += player->speed * delta_time;
    }

    if (player->x < 0) player->x = 0;
    if (player->x > screen_width - player->width) player->x = screen_width - player->width;
}

void player_render(SDL_Renderer *renderer, Player *player, SDL_Texture *texture) {
    if (player->hit_timer > 0.0f && ((int)(player->hit_timer * 15.0f) % 2 == 0)) {
        return;
    }
    SDL_Rect rect = { (int)player->x, (int)player->y, (int)player->width, (int)player->height };
    if (texture) {
        SDL_RenderCopy(renderer, texture, NULL, &rect);
    } else {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        SDL_RenderFillRect(renderer, &rect);
    }
}
