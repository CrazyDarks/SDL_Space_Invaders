#ifndef PLAYER_H
#define PLAYER_H

#include <SDL2/SDL.h>

typedef struct {
    float x, y;
    float width, height;
    float speed;
    int lives;
    int score;
    float hit_timer;
} Player;

void player_init(Player *player, float x, float y);
void player_update(Player *player, float delta_time, const Uint8 *key_state, int screen_width);
void player_render(SDL_Renderer *renderer, Player *player, SDL_Texture *texture);

#endif
