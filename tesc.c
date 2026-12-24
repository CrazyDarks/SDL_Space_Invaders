#include <SDL2/SDL.h>
#include <stdbool.h>

int main(int argc, char * argv[]) 
{
  
  SDL_Init(SDL_INIT_VIDEO);

  SDL_Window * window = SDL_CreateWindow(
    "SDL_Frist_Window", //nazev
    100,
    100,
    800,
    600,
    SDL_WINDOW_SHOWN
  );

  SDL_Renderer * renderer = SDL_CreateRenderer(
    window,
    -1,
    SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC
  );

  SDL_Event event;
  int running = 1;
  int line_x = 100;
  int line_y = 100;

  while(running == 1) 
  {
    while(SDL_PollEvent(&event))
    {
      if (event.type == SDL_QUIT) 
      {
        running = 0;
      }
    line_x++;
    }
    SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);
  
    SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);
    SDL_RenderDrawLine(renderer, line_x, 50, line_x, 250);
    SDL_RenderPresent(renderer);
    
  }

 
  SDL_DestroyRenderer(renderer);
  SDL_DestroyWindow(window);
  SDL_Quit();
  
  return 0;
}