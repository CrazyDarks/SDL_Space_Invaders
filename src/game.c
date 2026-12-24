#include "game.h"
#include "player.h"
#include "bullet.h"
#include "enemy.h"
#include <stdio.h>

void run_game(void) {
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

    int running = 1;
    SDL_Event event;
    Uint64 last_time = SDL_GetPerformanceCounter();
    float shoot_timer = 0.0f;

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

        // Оновлення куль та ворогів
        bullets_update(bullets, MAX_BULLETS, delta_time, 600);
        enemies_update(enemies, MAX_ENEMIES, delta_time);

        // Рендеринг
        SDL_SetRenderDrawColor(renderer, 15, 15, 30, 255);
        SDL_RenderClear(renderer);

        enemies_render(renderer, enemies, MAX_ENEMIES, enemyTextures);
        player_render(renderer, &player, shipTexture);
        bullets_render(renderer, bullets, MAX_BULLETS, laserTexture);

        SDL_RenderPresent(renderer);
    }

    if (shipTexture) SDL_DestroyTexture(shipTexture);
    if (laserTexture) SDL_DestroyTexture(laserTexture);
    if (enemyTextures[0]) SDL_DestroyTexture(enemyTextures[0]);
    if (enemyTextures[1]) SDL_DestroyTexture(enemyTextures[1]);
    if (enemyTextures[2]) SDL_DestroyTexture(enemyTextures[2]);
    if (enemyTextures[3]) SDL_DestroyTexture(enemyTextures[3]);

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}
