#include "bunker.h"

void bunkers_init(BunkerBlock blocks[], int max) {
    for (int i = 0; i < max; i++) {
        blocks[i].x = 0.0f;
        blocks[i].y = 0.0f;
        blocks[i].width = 0.0f;
        blocks[i].height = 0.0f;
        blocks[i].health = 0;
        blocks[i].max_health = 3;
        blocks[i].active = 0;
    }
}

void bunkers_spawn(BunkerBlock blocks[], int max, int screen_width, float base_y) {
    const int num_bunkers = 4;
    const int rows = 3;
    const int cols = 5;
    const float block_w = 16.0f;
    const float block_h = 14.0f;
    const int pattern[3][5] = {
        {0, 1, 1, 1, 0},
        {1, 1, 1, 1, 1},
        {1, 1, 0, 1, 1}
    };

    float bunker_w = (float)cols * block_w;
    float gap = ((float)screen_width - (float)num_bunkers * bunker_w) / (float)(num_bunkers + 1);

    int count = 0;
    for (int b = 0; b < num_bunkers && count < max; b++) {
        float start_x = gap + (float)b * (bunker_w + gap);
        for (int r = 0; r < rows && count < max; r++) {
            for (int c = 0; c < cols && count < max; c++) {
                if (pattern[r][c]) {
                    blocks[count].x = start_x + (float)c * block_w;
                    blocks[count].y = base_y + (float)r * block_h;
                    blocks[count].width = block_w;
                    blocks[count].height = block_h;
                    blocks[count].health = 3;
                    blocks[count].max_health = 3;
                    blocks[count].active = 1;
                    count++;
                }
            }
        }
    }
}

void bunkers_render(SDL_Renderer *renderer, BunkerBlock blocks[], int max) {
    for (int i = 0; i < max; i++) {
        if (!blocks[i].active) {
            continue;
        }

        SDL_Rect rect = {
            (int)blocks[i].x,
            (int)blocks[i].y,
            (int)blocks[i].width,
            (int)blocks[i].height
        };

        if (blocks[i].health >= 3) {
            SDL_SetRenderDrawColor(renderer, 60, 210, 120, 255);
        } else if (blocks[i].health == 2) {
            SDL_SetRenderDrawColor(renderer, 225, 190, 55, 255);
        } else {
            SDL_SetRenderDrawColor(renderer, 215, 75, 55, 255);
        }
        SDL_RenderFillRect(renderer, &rect);

        SDL_SetRenderDrawColor(renderer, 20, 35, 30, 255);
        SDL_RenderDrawRect(renderer, &rect);
    }
}
