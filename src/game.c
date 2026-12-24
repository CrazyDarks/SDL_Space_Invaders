#include "game.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include "bunker.h"
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static int rects_overlap(float ax, float ay, float aw, float ah, float bx, float by, float bw, float bh) {
    return (ax < bx + bw && ax + aw > bx && ay < by + bh && ay + ah > by);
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

    SDL_Window *window = SDL_CreateWindow("Space Invaders", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_SHOWN);
    if (!window) {
        printf("SDL_CreateWindow Error: %s\n", SDL_GetError());
        IMG_Quit();
        SDL_Quit();
        return;
    }

    SDL_Renderer *renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) {
        printf("SDL_CreateRenderer Error: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        IMG_Quit();
        SDL_Quit();
        return;
    }

    // Завантаження текстур із папки Image/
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

    // Завантажуємо масив текстур для різних типів ворогів
    SDL_Texture *enemyTextures[4];
    enemyTextures[0] = IMG_LoadTexture(renderer, "Image/center_AI.png"); // тип 0: внутрішній блок
    enemyTextures[1] = IMG_LoadTexture(renderer, "Image/corner_AI.png"); // тип 1: кут корпусу
    enemyTextures[2] = IMG_LoadTexture(renderer, "Image/cannon_AI.png"); // тип 2: пушка
    enemyTextures[3] = IMG_LoadTexture(renderer, "Image/edge_AI.png");   // тип 3: прямий борт

    Player player;
    player_init(&player, 375.0f, 500.0f);

    Bullet bullets[MAX_BULLETS];
    bullets_init(bullets, MAX_BULLETS);

    Enemy enemies[MAX_ENEMIES];
    enemies_init(enemies, MAX_ENEMIES);
    enemies_spawn_swarm(enemies, MAX_ENEMIES);

    BunkerBlock bunkers[MAX_BUNKER_BLOCKS];
    bunkers_init(bunkers, MAX_BUNKER_BLOCKS);
    bunkers_spawn(bunkers, MAX_BUNKER_BLOCKS, 800, 425.0f);

    int running = 1;
    SDL_Event event;
    Uint64 last_time = SDL_GetPerformanceCounter();
    float shoot_timer = 0.0f;
    const float rocket_cooldown = 4.0f;
    float rocket_timer = rocket_cooldown;
    float swarm_dir = 1.0f;
    float swarm_speed = 70.0f;
    float enemy_shoot_timer = 0.0f;
    float enemy_shoot_interval = 0.9f;

    printf("Game started with normal player ship!\n");

    while (running) {
        Uint64 current_time = SDL_GetPerformanceCounter();
        float delta_time = (float)(current_time - last_time) / (float)SDL_GetPerformanceFrequency();
        last_time = current_time;
        if (delta_time > 0.05f) delta_time = 0.05f;

        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }
        }

        const Uint8 *key_state = SDL_GetKeyboardState(NULL);

        // Рух гравця
        player_update(&player, delta_time, key_state, 800);

        // Стрільба на ПРОБІЛ (Space)
        shoot_timer += delta_time;
        if (key_state[SDL_SCANCODE_SPACE] && shoot_timer >= 0.15f) {
            float spawn_x = player.x + (player.width / 2.0f) - 4.0f;
            float spawn_y = player.y;
            bullet_spawn(bullets, MAX_BULLETS, spawn_x, spawn_y);
            shoot_timer = 0.0f;
        }

        // Періодична ракета на E, R або Left Shift
        rocket_timer += delta_time;
        if (rocket_timer > rocket_cooldown) {
            rocket_timer = rocket_cooldown;
        }
        if ((key_state[SDL_SCANCODE_E] || key_state[SDL_SCANCODE_R] || key_state[SDL_SCANCODE_LSHIFT]) &&
            rocket_timer >= rocket_cooldown) {
            float spawn_x = player.x + (player.width / 2.0f) - 9.0f;
            float spawn_y = player.y - 10.0f;
            bullet_spawn_rocket(bullets, MAX_BULLETS, spawn_x, spawn_y);
            rocket_timer = 0.0f;
        }

        // Оновлення куль та ворогів
        bullets_update(bullets, MAX_BULLETS, delta_time, 600);
        enemies_update(enemies, MAX_ENEMIES, delta_time, 800, &swarm_dir, swarm_speed, 14.0f);
        enemies_try_shoot(enemies, MAX_ENEMIES, bullets, MAX_BULLETS, delta_time, &enemy_shoot_timer, enemy_shoot_interval);

        // Колізії куль із бункерами, ворогами та гравцем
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
                                        printf("Score: %d\n", player.score);
                                    }
                                }
                            }
                        } else {
                            enemies[e].health_enemy -= bullets[b].damage;
                            if (enemies[e].health_enemy <= 0) {
                                enemies[e].active_enemy = 0;
                                player.score += (enemies[e].enemy_type == 2) ? 30 : 10;
                                printf("Score: %d\n", player.score);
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
                    printf("Hit! Lives left: %d\n", player.lives);
                    if (player.lives <= 0) {
                        printf("Game Over! Final score: %d\n", player.score);
                        running = 0;
                    }
                }
            }
        }

        // Якщо ворог опустився на бункер — блок руйнується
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

        if (running && enemies_reached_player(enemies, MAX_ENEMIES, player.y)) {
            printf("Game Over! Enemies reached player. Final score: %d\n", player.score);
            running = 0;
        }

        if (running && enemies_count_active(enemies, MAX_ENEMIES) == 0) {
            printf("Wave cleared! Score: %d\n", player.score);
            enemies_init(enemies, MAX_ENEMIES);
            enemies_spawn_swarm(enemies, MAX_ENEMIES);
            swarm_dir = 1.0f;
            swarm_speed += 20.0f;
            enemy_shoot_interval -= 0.1f;
            if (enemy_shoot_interval < 0.35f) {
                enemy_shoot_interval = 0.35f;
            }
        }

        // Рендеринг
        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        enemies_render(renderer, enemies, MAX_ENEMIES, enemyTextures);
        bunkers_render(renderer, bunkers, MAX_BUNKER_BLOCKS);
        player_render(renderer, &player, shipTexture);
        bullets_render(renderer, bullets, MAX_BULLETS, laserTexture, rocketTexture);

        // Індикатор перезарядки ракети (лівий нижній кут)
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

        SDL_RenderPresent(renderer);
    }

    if (shipTexture) SDL_DestroyTexture(shipTexture);
    if (laserTexture) SDL_DestroyTexture(laserTexture);
    if (rocketTexture) SDL_DestroyTexture(rocketTexture);
    if (enemyTextures[0]) SDL_DestroyTexture(enemyTextures[0]);
    if (enemyTextures[1]) SDL_DestroyTexture(enemyTextures[1]);
    if (enemyTextures[2]) SDL_DestroyTexture(enemyTextures[2]);
    if (enemyTextures[3]) SDL_DestroyTexture(enemyTextures[3]);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}
