#include "game.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "bunker.h"
#include "score.h"
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef enum {
    STATE_MENU,
    STATE_PLAYING,
    STATE_GAMEOVER
} GameState;

static int rects_overlap(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh) {
    return (ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by);
}

static int point_in_rect(int px, int py, SDL_Rect r) {
    return (px >= r.x && px < r.x + r.w && py >= r.y && py < r.y + r.h);
}

static void render_text(SDL_Renderer *renderer, TTF_Font *font, const char *text, int x, int y, SDL_Color color, int centered) {
    if (!font || !text || !text[0]) {
        return;
    }
    SDL_Surface *surf = TTF_RenderText_Blended(font, text, color);
    if (!surf) {
        return;
    }
    SDL_Texture *tex = SDL_CreateTextureFromSurface(renderer, surf);
    if (tex) {
        SDL_Rect dst = { centered ? (x - surf->w / 2) : x, y, surf->w, surf->h };
        SDL_RenderCopy(renderer, tex, NULL, &dst);
        SDL_DestroyTexture(tex);
    }
    SDL_FreeSurface(surf);
}

#define MAX_EXPLOSIONS 32

typedef struct {
    float x, y;
    float max_radius;
    float timer;
    float duration;
    int active;
} Explosion;

static void explosions_init(Explosion ex[], int max) {
    for (int i = 0; i < max; i++) {
        ex[i].active = 0;
        ex[i].x = 0.0f;
        ex[i].y = 0.0f;
        ex[i].max_radius = 0.0f;
        ex[i].timer = 0.0f;
        ex[i].duration = 0.2f;
    }
}

static void explosion_spawn(Explosion ex[], int max, float x, float y, float max_radius, float duration) {
    for (int i = 0; i < max; i++) {
        if (!ex[i].active) {
            ex[i].x = x;
            ex[i].y = y;
            ex[i].max_radius = max_radius;
            ex[i].timer = 0.0f;
            ex[i].duration = duration;
            ex[i].active = 1;
            break;
        }
    }
}

static void explosions_update(Explosion ex[], int max, float delta_time) {
    for (int i = 0; i < max; i++) {
        if (ex[i].active) {
            ex[i].timer += delta_time;
            if (ex[i].timer >= ex[i].duration) {
                ex[i].active = 0;
            }
        }
    }
}

static void explosions_render(SDL_Renderer *renderer, Explosion ex[], int max) {
    static const float dirs[8][2] = {
        { 1.0f, 0.0f }, { -1.0f, 0.0f }, { 0.0f, 1.0f }, { 0.0f, -1.0f },
        { 0.707f, 0.707f }, { -0.707f, 0.707f }, { 0.707f, -0.707f }, { -0.707f, -0.707f }
    };

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    for (int i = 0; i < max; i++) {
        if (!ex[i].active) {
            continue;
        }

        float p = ex[i].timer / ex[i].duration;
        if (p < 0.0f) p = 0.0f;
        if (p > 1.0f) p = 1.0f;

        float r = ex[i].max_radius * (0.25f + 0.75f * p);
        Uint8 alpha = (Uint8)((1.0f - p) * 230.0f);

        
        int outer_sz = (int)(2.0f * r);
        SDL_Rect outer_rect = { (int)(ex[i].x - r), (int)(ex[i].y - r), outer_sz, outer_sz };
        SDL_SetRenderDrawColor(renderer, 235, 55, 25, (Uint8)(alpha * 0.7f));
        SDL_RenderFillRect(renderer, &outer_rect);

        
        float mid_r = r * 0.65f;
        int mid_sz = (int)(2.0f * mid_r);
        SDL_Rect mid_rect = { (int)(ex[i].x - mid_r), (int)(ex[i].y - mid_r), mid_sz, mid_sz };
        SDL_SetRenderDrawColor(renderer, 255, 145, 20, alpha);
        SDL_RenderFillRect(renderer, &mid_rect);

        
        if (p < 0.7f) {
            float core_r = r * 0.325f;
            int core_sz = (int)(2.0f * core_r);
            SDL_Rect core_rect = { (int)(ex[i].x - core_r), (int)(ex[i].y - core_r), core_sz, core_sz };
            SDL_SetRenderDrawColor(renderer, 255, 245, 170, alpha);
            SDL_RenderFillRect(renderer, &core_rect);
        }

        float dist = ex[i].max_radius * (0.3f + 1.0f * p);
        int spark_sz = (int)(6.0f - 3.0f * p);
        if (spark_sz < 3) spark_sz = 3;
        for (int d = 0; d < 8; d++) {
            int sx = (int)(ex[i].x + dirs[d][0] * dist) - spark_sz / 2;
            int sy = (int)(ex[i].y + dirs[d][1] * dist) - spark_sz / 2;
            SDL_Rect spark_rect = { sx, sy, spark_sz, spark_sz };
            if (d % 2 == 0) {
                SDL_SetRenderDrawColor(renderer, 255, 230, 100, alpha);
            } else {
                SDL_SetRenderDrawColor(renderer, 255, 130, 30, alpha);
            }
            SDL_RenderFillRect(renderer, &spark_rect);
        }
    }

    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_NONE);
}

static void start_new_game(Player *player, Bullet bullets[], Enemy enemies[], BunkerBlock bunkers[],
                           Explosion explosions[], int difficulty, int *wave, float *swarm_dir, float *swarm_speed,
                           float *enemy_shoot_timer, float *enemy_shoot_interval,
                           float *rocket_cooldown, float *rocket_timer, float *shoot_timer) {
    player_init(player, 375.0f, 500.0f);
    bullets_init(bullets, MAX_BULLETS);
    enemies_init(enemies, MAX_ENEMIES);
    enemies_spawn_swarm(enemies, MAX_ENEMIES);
    bunkers_init(bunkers, MAX_BUNKER_BLOCKS);
    bunkers_spawn(bunkers, MAX_BUNKER_BLOCKS, 800, 425.0f);
    explosions_init(explosions, MAX_EXPLOSIONS);

    if (difficulty == 0) {
        player->lives = 5;
        *swarm_speed = 50.0f;
        *enemy_shoot_interval = 1.2f;
        *rocket_cooldown = 3.0f;
    } else if (difficulty == 2) {
        player->lives = 2;
        *swarm_speed = 100.0f;
        *enemy_shoot_interval = 0.6f;
        *rocket_cooldown = 5.0f;
    } else {
        player->lives = 3;
        *swarm_speed = 70.0f;
        *enemy_shoot_interval = 0.9f;
        *rocket_cooldown = 4.0f;
    }

    *wave = 1;
    *swarm_dir = 1.0f;
    *enemy_shoot_timer = 0.0f;
    *rocket_timer = *rocket_cooldown;
    *shoot_timer = 0.0f;
}

static void render_highscores(SDL_Renderer *renderer, TTF_Font *font, const int highscores[], int count, int center_x, int start_y) {
    SDL_Color gold = { 255, 215, 90, 255 };
    SDL_Color light = { 220, 225, 240, 255 };
    SDL_Color muted = { 150, 160, 180, 255 };

    render_text(renderer, font, "TOP SCORES", center_x, start_y, gold, 1);

    if (count <= 0) {
        render_text(renderer, font, "No scores yet", center_x, start_y + 30, muted, 1);
        return;
    }

    for (int i = 0; i < count; i++) {
        char buf[64];
        snprintf(buf, sizeof(buf), "%d.  %d", i + 1, highscores[i]);
        render_text(renderer, font, buf, center_x, start_y + 30 + i * 26, light, 1);
    }
}

void run_game(void) {
    srand((unsigned int)time(NULL));
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        printf("SDL_Init Error: %s\n", SDL_GetError());
        return;
    }

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG)) {
        printf("IMG_Init Error: %s\n", IMG_GetError());
        SDL_Quit();
        return;
    }

    if (TTF_Init() != 0) {
        printf("TTF_Init Error: %s\n", TTF_GetError());
        IMG_Quit();
        SDL_Quit();
        return;
    }

    SDL_Window *window = SDL_CreateWindow("Space Invaders", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        TTF_Quit();
        IMG_Quit();
        SDL_Quit();
        return;
    }

    TTF_Font *fontLarge = TTF_OpenFont("arial.ttf", 36);
    if (!fontLarge) {
        printf("Warning: Failed to load arial.ttf (36): %s\n", TTF_GetError());
    }
    TTF_Font *fontSmall = TTF_OpenFont("arial.ttf", 20);
    if (!fontSmall) {
        printf("Warning: Failed to load arial.ttf (20): %s\n", TTF_GetError());
    }

    SDL_Texture *shipTexture = IMG_LoadTexture(renderer, "Image/Ship1.2.png");
    if (!shipTexture) {
        printf("Warning: Failed to load Image/Ship1.2.png: %s\n", SDL_GetError());
    }

    SDL_Texture *laserTexture = IMG_LoadTexture(renderer, "Image/Laser1.2.png");
    if (!laserTexture) {
        printf("Warning: Failed to load Image/Laser1.2.png: %s\n", SDL_GetError());
    }

    SDL_Texture *rocketTexture = IMG_LoadTexture(renderer, "Image/Raketa1.2.png");
    if (!rocketTexture) {
        printf("Warning: Failed to load Image/Raketa1.2.png: %s\n", SDL_GetError());
    }

    SDL_Texture *heartTexture = IMG_LoadTexture(renderer, "Image/Heart1.2.png");
    if (!heartTexture) {
        printf("Warning: Failed to load Image/Heart1.2.png: %s\n", SDL_GetError());
    }

    SDL_Texture *playBtnTexture = IMG_LoadTexture(renderer, "Image/Button_Play_AI.png");
    if (!playBtnTexture) {
        printf("Warning: Failed to load Image/Button_Play_AI.png: %s\n", SDL_GetError());
    }

    SDL_Texture *exitBtnTexture = IMG_LoadTexture(renderer, "Image/Button_Exit_AI.png");
    if (!exitBtnTexture) {
        printf("Warning: Failed to load Image/Button_Exit_AI.png: %s\n", SDL_GetError());
    }

    
    SDL_Texture *enemyTextures[4];
    enemyTextures[0] = IMG_LoadTexture(renderer, "Image/center_AI.png"); 
    enemyTextures[1] = IMG_LoadTexture(renderer, "Image/corner_AI.png"); 
    enemyTextures[2] = IMG_LoadTexture(renderer, "Image/cannon_AI.png"); 
    enemyTextures[3] = IMG_LoadTexture(renderer, "Image/edge_AI.png");   

    Player player;
    Bullet bullets[MAX_BULLETS];
    Enemy enemies[MAX_ENEMIES];
    BunkerBlock bunkers[MAX_BUNKER_BLOCKS];
    Explosion explosions[MAX_EXPLOSIONS];

    int highscores[MAX_HIGHSCORES];
    int highscore_count = scores_load(highscores, MAX_HIGHSCORES, HIGHSCORES_FILE);

    GameState state = STATE_MENU;
    int difficulty = 1; 
    int wave = 1;

    float shoot_timer = 0.0f;
    float rocket_cooldown = 4.0f;
    float rocket_timer = 4.0f;
    float swarm_dir = 1.0f;
    float swarm_speed = 70.0f;
    float enemy_shoot_timer = 0.0f;
    float enemy_shoot_interval = 0.9f;

    start_new_game(&player, bullets, enemies, bunkers, explosions, difficulty, &wave,
                   &swarm_dir, &swarm_speed, &enemy_shoot_timer, &enemy_shoot_interval,
                   &rocket_cooldown, &rocket_timer, &shoot_timer);

    SDL_Rect diffRects[3] = {
        { 190, 140, 120, 36 },
        { 340, 140, 120, 36 },
        { 490, 140, 120, 36 }
    };
    const char *diffLabels[3] = { "EASY", "NORMAL", "HARD" };
    SDL_Rect playRect = { 236, 200, 144, 60 };
    SDL_Rect exitRect = { 420, 200, 144, 60 };

    int running = 1;
    SDL_Event event;
    Uint64 last_time = SDL_GetPerformanceCounter();

    printf("Game initialized! Showing start menu.\n");

    while (running) {
        Uint64 current_time = SDL_GetPerformanceCounter();
        float delta_time = (float)(current_time - last_time) / (float)SDL_GetPerformanceFrequency();
        last_time = current_time;
        if (delta_time > 0.05f) delta_time = 0.05f;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            } else if (state == STATE_MENU) {
                if (event.type == SDL_KEYDOWN) {
                    if (event.key.keysym.sym == SDLK_LEFT || event.key.keysym.sym == SDLK_a) {
                        difficulty = (difficulty + 2) % 3;
                    } else if (event.key.keysym.sym == SDLK_RIGHT || event.key.keysym.sym == SDLK_d) {
                        difficulty = (difficulty + 1) % 3;
                    } else if (event.key.keysym.sym == SDLK_1) {
                        difficulty = 0;
                    } else if (event.key.keysym.sym == SDLK_2) {
                        difficulty = 1;
                    } else if (event.key.keysym.sym == SDLK_3) {
                        difficulty = 2;
                    } else if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                        start_new_game(&player, bullets, enemies, bunkers, explosions, difficulty, &wave,
                                       &swarm_dir, &swarm_speed, &enemy_shoot_timer, &enemy_shoot_interval,
                                       &rocket_cooldown, &rocket_timer, &shoot_timer);
                        state = STATE_PLAYING;
                    } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                        running = 0;
                    }
                } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                    int mx = event.button.x;
                    int my = event.button.y;
                    for (int i = 0; i < 3; i++) {
                        if (point_in_rect(mx, my, diffRects[i])) {
                            difficulty = i;
                        }
                    }
                    if (point_in_rect(mx, my, playRect)) {
                        start_new_game(&player, bullets, enemies, bunkers, explosions, difficulty, &wave,
                                       &swarm_dir, &swarm_speed, &enemy_shoot_timer, &enemy_shoot_interval,
                                       &rocket_cooldown, &rocket_timer, &shoot_timer);
                        state = STATE_PLAYING;
                    } else if (point_in_rect(mx, my, exitRect)) {
                        running = 0;
                    }
                }
            } else if (state == STATE_PLAYING) {
                if (event.type == SDL_KEYDOWN && event.key.keysym.sym == SDLK_ESCAPE) {
                    state = STATE_MENU;
                }
            } else if (state == STATE_GAMEOVER) {
                if (event.type == SDL_KEYDOWN) {
                    if (event.key.keysym.sym == SDLK_RETURN || event.key.keysym.sym == SDLK_SPACE) {
                        start_new_game(&player, bullets, enemies, bunkers, explosions, difficulty, &wave,
                                       &swarm_dir, &swarm_speed, &enemy_shoot_timer, &enemy_shoot_interval,
                                       &rocket_cooldown, &rocket_timer, &shoot_timer);
                        state = STATE_PLAYING;
                    } else if (event.key.keysym.sym == SDLK_ESCAPE) {
                        state = STATE_MENU;
                    }
                } else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT) {
                    int mx = event.button.x;
                    int my = event.button.y;
                    if (point_in_rect(mx, my, playRect)) {
                        start_new_game(&player, bullets, enemies, bunkers, explosions, difficulty, &wave,
                                       &swarm_dir, &swarm_speed, &enemy_shoot_timer, &enemy_shoot_interval,
                                       &rocket_cooldown, &rocket_timer, &shoot_timer);
                        state = STATE_PLAYING;
                    } else if (point_in_rect(mx, my, exitRect)) {
                        state = STATE_MENU;
                    }
                }
            }
        }

        if (state == STATE_PLAYING) {
            const Uint8 *key_state = SDL_GetKeyboardState(NULL);

            player_update(&player, delta_time, key_state, 800);

            shoot_timer += delta_time;
            if (key_state[SDL_SCANCODE_SPACE] && shoot_timer >= 0.15f) {
                float spawn_x = player.x + (player.width / 2.0f) - 4.0f;
                float spawn_y = player.y;
                bullet_spawn(bullets, MAX_BULLETS, spawn_x, spawn_y);
                shoot_timer = 0.0f;
            }

            rocket_timer += delta_time;
            if (rocket_timer > rocket_cooldown) {
                rocket_timer = rocket_cooldown;
            }
            if ((key_state[SDL_SCANCODE_E]) &&
                rocket_timer >= rocket_cooldown) {
                float spawn_x = player.x + (player.width / 2.0f) - 9.0f;
                float spawn_y = player.y - 10.0f;
                bullet_spawn_rocket(bullets, MAX_BULLETS, spawn_x, spawn_y);
                rocket_timer = 0.0f;
            }

            bullets_update(bullets, MAX_BULLETS, delta_time, 600);
            enemies_update(enemies, MAX_ENEMIES, delta_time, 800, &swarm_dir, swarm_speed, 14.0f);
            enemies_try_shoot(enemies, MAX_ENEMIES, bullets, MAX_BULLETS, delta_time, &enemy_shoot_timer, enemy_shoot_interval);
            explosions_update(explosions, MAX_EXPLOSIONS, delta_time);

            for (int b = 0; b < MAX_BULLETS; b++) {
                if (!bullets[b].active) {
                    continue;
                }

                int hit_bunker = 0;
                for (int k = 0; k < MAX_BUNKER_BLOCKS; k++) {
                    if (!bunkers[k].active) {
                        continue;
                    }
                    if (rects_overlap(bullets[b].x, bullets[b].y, bullets[b].width, bullets[b].height,
                                      bunkers[k].x, bunkers[k].y, bunkers[k].width, bunkers[k].height)) {
                        bullets[b].active = 0;
                        if (bullets[b].is_enemy) {
                            bunkers[k].health--;
                            if (bunkers[k].health <= 0) {
                                bunkers[k].active = 0;
                                explosion_spawn(explosions, MAX_EXPLOSIONS,
                                                bunkers[k].x + bunkers[k].width / 2.0f,
                                                bunkers[k].y + bunkers[k].height / 2.0f,
                                                16.0f, 0.16f);
                            }
                        }
                        hit_bunker = 1;
                        break;
                    }
                }
                if (hit_bunker) {
                    continue;
                }

                if (!bullets[b].is_enemy) {
                    for (int e = 0; e < MAX_ENEMIES; e++) {
                        if (!enemies[e].active_enemy) {
                            continue;
                        }
                        if (rects_overlap(bullets[b].x, bullets[b].y, bullets[b].width, bullets[b].height,
                                          enemies[e].x, enemies[e].y, enemies[e].width, enemies[e].height)) {
                            bullets[b].active = 0;
                            if (bullets[b].is_rocket) {
                                float cx = enemies[e].x + enemies[e].width / 2.0f;
                                float cy = enemies[e].y + enemies[e].height / 2.0f;
                                explosion_spawn(explosions, MAX_EXPLOSIONS, cx, cy, 60.0f, 0.38f);
                                for (int s = 0; s < MAX_ENEMIES; s++) {
                                    if (!enemies[s].active_enemy) {
                                        continue;
                                    }
                                    float sx = enemies[s].x + enemies[s].width / 2.0f;
                                    float sy = enemies[s].y + enemies[s].height / 2.0f;
                                    float dx = sx - cx;
                                    float dy = sy - cy;
                                    if (dx * dx + dy * dy <= 55.0f * 55.0f) {
                                        enemies[s].health_enemy -= bullets[b].damage;
                                        if (enemies[s].health_enemy <= 0) {
                                            enemies[s].active_enemy = 0;
                                            player.score += (enemies[s].enemy_type == 2) ? 30 : 10;
                                        }
                                    }
                                }
                            } else {
                                enemies[e].health_enemy -= bullets[b].damage;
                                if (enemies[e].health_enemy <= 0) {
                                    enemies[e].active_enemy = 0;
                                    player.score += (enemies[e].enemy_type == 2) ? 30 : 10;
                                    explosion_spawn(explosions, MAX_EXPLOSIONS,
                                                    enemies[e].x + enemies[e].width / 2.0f,
                                                    enemies[e].y + enemies[e].height / 2.0f,
                                                    22.0f, 0.20f);
                                }
                            }
                            break;
                        }
                    }
                } else if (player.hit_timer <= 0.0f) {
                    if (rects_overlap(bullets[b].x, bullets[b].y, bullets[b].width, bullets[b].height,
                                      player.x, player.y, player.width, player.height)) {
                        bullets[b].active = 0;
                        player.lives--;
                        player.hit_timer = 1.0f;
                        explosion_spawn(explosions, MAX_EXPLOSIONS,
                                        player.x + player.width / 2.0f,
                                        player.y + player.height / 2.0f,
                                        32.0f, 0.28f);
                        if (player.lives <= 0) {
                            printf("Game Over! Final score: %d\n", player.score);
                            highscore_count = scores_add(highscores, highscore_count, MAX_HIGHSCORES, player.score);
                            scores_save(highscores, highscore_count, HIGHSCORES_FILE);
                            state = STATE_GAMEOVER;
                            break;
                        }
                    }
                }
            }

            if (state == STATE_PLAYING) {
                for (int e = 0; e < MAX_ENEMIES; e++) {
                    if (!enemies[e].active_enemy) {
                        continue;
                    }
                    for (int k = 0; k < MAX_BUNKER_BLOCKS; k++) {
                        if (!bunkers[k].active) {
                            continue;
                        }
                        if (rects_overlap(enemies[e].x, enemies[e].y, enemies[e].width, enemies[e].height,
                                          bunkers[k].x, bunkers[k].y, bunkers[k].width, bunkers[k].height)) {
                            bunkers[k].active = 0;
                        }
                    }
                }
            }

            if (state == STATE_PLAYING && enemies_reached_player(enemies, MAX_ENEMIES, player.y)) {
                printf("Game Over! Enemies reached player. Final score: %d\n", player.score);
                highscore_count = scores_add(highscores, highscore_count, MAX_HIGHSCORES, player.score);
                scores_save(highscores, highscore_count, HIGHSCORES_FILE);
                state = STATE_GAMEOVER;
            }

            if (state == STATE_PLAYING && enemies_count_active(enemies, MAX_ENEMIES) == 0) {
                wave++;
                printf("Wave cleared! Starting wave %d. Score: %d\n", wave, player.score);
                enemies_init(enemies, MAX_ENEMIES);
                enemies_spawn_swarm(enemies, MAX_ENEMIES);
                swarm_dir = 1.0f;
                swarm_speed += 20.0f;
                enemy_shoot_interval -= 0.1f;
                if (enemy_shoot_interval < 0.35f) {
                    enemy_shoot_interval = 0.35f;
                }
            }
        }

        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        if (state == STATE_MENU) {
            SDL_Color titleColor = { 100, 230, 255, 255 };
            SDL_Color white = { 240, 240, 250, 255 };
            SDL_Color muted = { 165, 175, 200, 255 };
            int mx = 0, my = 0;
            SDL_GetMouseState(&mx, &my);

            render_text(renderer, fontLarge, "SPACE INVADERS", 400, 40, titleColor, 1);
            render_text(renderer, fontSmall, "DIFFICULTY:", 400, 108, white, 1);

            for (int i = 0; i < 3; i++) {
                if (difficulty == i) {
                    SDL_SetRenderDrawColor(renderer, 120, 70, 210, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 40, 45, 70, 255);
                }
                SDL_RenderFillRect(renderer, &diffRects[i]);

                if (difficulty == i) {
                    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 110, 120, 150, 255);
                }
                SDL_RenderDrawRect(renderer, &diffRects[i]);

                render_text(renderer, fontSmall, diffLabels[i], diffRects[i].x + diffRects[i].w / 2, diffRects[i].y + 7, white, 1);
            }

            int hoverPlay = point_in_rect(mx, my, playRect);
            int hoverExit = point_in_rect(mx, my, exitRect);

            if (playBtnTexture) {
                if (hoverPlay) {
                    SDL_SetTextureColorMod(playBtnTexture, 255, 255, 255);
                } else {
                    SDL_SetTextureColorMod(playBtnTexture, 215, 220, 230);
                }
                SDL_RenderCopy(renderer, playBtnTexture, NULL, &playRect);
            } else {
                SDL_SetRenderDrawColor(renderer, 50, 180, 90, 255);
                SDL_RenderFillRect(renderer, &playRect);
                render_text(renderer, fontSmall, "PLAY", playRect.x + playRect.w / 2, playRect.y + 18, white, 1);
            }

            if (exitBtnTexture) {
                if (hoverExit) {
                    SDL_SetTextureColorMod(exitBtnTexture, 255, 255, 255);
                } else {
                    SDL_SetTextureColorMod(exitBtnTexture, 215, 220, 230);
                }
                SDL_RenderCopy(renderer, exitBtnTexture, NULL, &exitRect);
            } else {
                SDL_SetRenderDrawColor(renderer, 190, 60, 60, 255);
                SDL_RenderFillRect(renderer, &exitRect);
                render_text(renderer, fontSmall, "EXIT", exitRect.x + exitRect.w / 2, exitRect.y + 18, white, 1);
            }

            render_text(renderer, fontSmall, "Move: A/D or Arrows | Laser: Space | Rocket: E", 400, 290, muted, 1);
            render_highscores(renderer, fontSmall, highscores, highscore_count, 400, 345);
        } else if (state == STATE_PLAYING) {
            enemies_render(renderer, enemies, MAX_ENEMIES, enemyTextures);
            bunkers_render(renderer, bunkers, MAX_BUNKER_BLOCKS);
            player_render(renderer, &player, shipTexture);
            bullets_render(renderer, bullets, MAX_BULLETS, laserTexture, rocketTexture);
            explosions_render(renderer, explosions, MAX_EXPLOSIONS);

            SDL_Color hudColor = { 235, 240, 255, 255 };
            char hud_buf[64];
            snprintf(hud_buf, sizeof(hud_buf), "SCORE: %d   WAVE: %d", player.score, wave);
            render_text(renderer, fontSmall, hud_buf, 16, 12, hudColor, 0);

            for (int i = 0; i < player.lives; i++) {
                SDL_Rect heart_rect = { 760 - i * 28, 12, 24, 24 };
                if (heartTexture) {
                    SDL_RenderCopy(renderer, heartTexture, NULL, &heart_rect);
                } else {
                    SDL_SetRenderDrawColor(renderer, 230, 50, 70, 255);
                    SDL_RenderFillRect(renderer, &heart_rect);
                }
            }

            if (rocketTexture) {
                SDL_Rect icon_rect = { 12, 560, 16, 26 };
                SDL_RenderCopy(renderer, rocketTexture, NULL, &icon_rect);
            }
            SDL_Rect bar_bg = { 34, 568, 100, 12 };
            SDL_SetRenderDrawColor(renderer, 40, 40, 60, 255);
            SDL_RenderFillRect(renderer, &bar_bg);
            int fill_w = (int)(100.0f * (rocket_timer / rocket_cooldown));
            if (fill_w > 0) {
                SDL_Rect bar_fill = { 34, 568, fill_w, 12 };
                if (rocket_timer >= rocket_cooldown) {
                    SDL_SetRenderDrawColor(renderer, 180, 80, 255, 255);
                } else {
                    SDL_SetRenderDrawColor(renderer, 220, 140, 50, 255);
                }
                SDL_RenderFillRect(renderer, &bar_fill);
            }
            SDL_SetRenderDrawColor(renderer, 160, 170, 190, 255);
            SDL_RenderDrawRect(renderer, &bar_bg);

            SDL_Color labelColor = { 190, 195, 220, 255 };
            render_text(renderer, fontSmall, "E", 142, 562, labelColor, 0);
        } else if (state == STATE_GAMEOVER) {
            SDL_Color red = { 255, 80, 80, 255 };
            SDL_Color white = { 240, 240, 250, 255 };
            SDL_Color muted = { 170, 180, 200, 255 };

            render_text(renderer, fontLarge, "GAME OVER", 400, 90, red, 1);

            char score_buf[64];
            snprintf(score_buf, sizeof(score_buf), "FINAL SCORE: %d   (WAVE %d)", player.score, wave);
            render_text(renderer, fontSmall, score_buf, 400, 160, white, 1);

            render_highscores(renderer, fontSmall, highscores, highscore_count, 400, 220);

            render_text(renderer, fontSmall, "ENTER / SPACE - Play Again   |   ESC - Menu", 400, 480, muted, 1);
        }

        SDL_RenderPresent(renderer);
    }

    if (shipTexture) SDL_DestroyTexture(shipTexture);
    if (laserTexture) SDL_DestroyTexture(laserTexture);
    if (rocketTexture) SDL_DestroyTexture(rocketTexture);
    if (heartTexture) SDL_DestroyTexture(heartTexture);
    if (playBtnTexture) SDL_DestroyTexture(playBtnTexture);
    if (exitBtnTexture) SDL_DestroyTexture(exitBtnTexture);
    if (enemyTextures[0]) SDL_DestroyTexture(enemyTextures[0]);
    if (enemyTextures[1]) SDL_DestroyTexture(enemyTextures[1]);
    if (enemyTextures[2]) SDL_DestroyTexture(enemyTextures[2]);
    if (enemyTextures[3]) SDL_DestroyTexture(enemyTextures[3]);

    if (fontLarge) TTF_CloseFont(fontLarge);
    if (fontSmall) TTF_CloseFont(fontSmall);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    TTF_Quit();
    IMG_Quit();
    SDL_Quit();
}
