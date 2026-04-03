#include <SDL2/SDL.h>
#include <stdio.h>
#include <stdbool.h>
#include <math.h>


int main(int argc, char* argv[]) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_JOYSTICK) < 0) {
        printf("ERROR: SDL_Init failed: %s\n", SDL_GetError());
        return 1;
    }
    
    SDL_Window* window = SDL_CreateWindow(
        "Mouse test",
        SDL_WINDOWPOS_UNDEFINED,
        SDL_WINDOWPOS_UNDEFINED,
        1920, 1080,
        SDL_WINDOW_FULLSCREEN_DESKTOP
    );
    
    if (!window) {
        printf("ERROR: SDL_CreateWindow failed: %s\n", SDL_GetError());
        SDL_Quit();
        return 1;
    }
    
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_SOFTWARE);
    if (!renderer) {
        printf("ERROR: SDL_CreateRenderer failed: %s\n", SDL_GetError());
        SDL_DestroyWindow(window);
        SDL_Quit();
        return 1;
    }
    if (SDL_NumJoysticks() > 0) {
		SDL_Joystick* joystick = SDL_JoystickOpen(0);
		printf("Joystick opened, touchpad should work\n");
	    } else {
		printf("No joystick detected, touchpad may not work\n");
	    }
    
    bool running = true;
    SDL_Event event;
    
    int cursor_x = 960;
    int cursor_y = 540;
    
    typedef struct { int x, y, color; } Point;
    Point points[1000];
    int pointCount = 0;
    
    while (running) {
        
        while (SDL_PollEvent(&event)) {
            switch (event.type) {
                case SDL_QUIT:
                    running = false;
                    break;
                    
                case SDL_KEYDOWN:
                    if (event.key.keysym.sym == SDLK_ESCAPE) {
                        running = false;
                    }
                    if (event.key.keysym.sym == SDLK_c) {
                        pointCount = 0;
                    }
                    break;
                    
                case SDL_MOUSEMOTION:
                    cursor_x = event.motion.x;
                    cursor_y = event.motion.y;
                    break;
            }
        }
        
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);
        
        SDL_SetRenderDrawColor(renderer, 40, 40, 40, 255);
        for (int x = 0; x < 1920; x += 100) {
            SDL_RenderDrawLine(renderer, x, 0, x, 1080);
        }
        for (int y = 0; y < 1080; y += 100) {
            SDL_RenderDrawLine(renderer, 0, y, 1920, y);
        }
        
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);
        for (int i = 0; i < pointCount; i++) {
            SDL_Rect rect = {points[i].x - 5, points[i].y - 5, 10, 10};
            SDL_RenderFillRect(renderer, &rect);
        }
        
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
        SDL_RenderDrawLine(renderer, cursor_x - 25, cursor_y, cursor_x - 8, cursor_y);
        SDL_RenderDrawLine(renderer, cursor_x + 8, cursor_y, cursor_x + 25, cursor_y);
        SDL_RenderDrawLine(renderer, cursor_x, cursor_y - 25, cursor_x, cursor_y - 8);
        SDL_RenderDrawLine(renderer, cursor_x, cursor_y + 8, cursor_x, cursor_y + 25);
        
        for (int a = 0; a < 360; a += 30) {
            float rad = a * 3.14159f / 180.0f;
            int x2 = cursor_x + (int)(12 * cos(rad));
            int y2 = cursor_y + (int)(12 * sin(rad));
            if (x2 >= 0 && x2 < 1920 && y2 >= 0 && y2 < 1080) {
                SDL_RenderDrawPoint(renderer, x2, y2);
            }
        }
        
        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }
    
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    
    return 0;
}
