#include <SDL2/SDL.h>

const int SCREEN_WIDTH = 800;
const int SCREEN_HEIGHT = 600;
const int WORLD_WIDTH = 2000;
const int WORLD_HEIGHT = 1500;

struct Player {
    int x, y; // координаты в мире
    int w, h;
    int speed = 5;
};

int main() {
    SDL_Init(SDL_INIT_VIDEO);
    SDL_Window* window = SDL_CreateWindow("Camera Example", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          SCREEN_WIDTH, SCREEN_HEIGHT, 0);
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);

    Player player{100, 100, 50, 50};
    SDL_Rect camera = {0, 0, SCREEN_WIDTH, SCREEN_HEIGHT};

    bool running = true;
    SDL_Event e;

    while (running) {
        while (SDL_PollEvent(&e)) {
            if (e.type == SDL_QUIT) running = false;
        }

        const Uint8* state = SDL_GetKeyboardState(NULL);
        if (state[SDL_SCANCODE_W]) player.y -= player.speed;
        if (state[SDL_SCANCODE_S]) player.y += player.speed;
        if (state[SDL_SCANCODE_A]) player.x -= player.speed;
        if (state[SDL_SCANCODE_D]) player.x += player.speed;

        // --- Камера следует за игроком ---
        camera.x = player.x + player.w / 2 - SCREEN_WIDTH / 2;
        camera.y = player.y + player.h / 2 - SCREEN_HEIGHT / 2;

        // --- Ограничиваем движение камеры границами мира ---
        if (camera.x < 0) camera.x = 0;
        if (camera.y < 0) camera.y = 0;
        if (camera.x > WORLD_WIDTH - camera.w) camera.x = WORLD_WIDTH - camera.w;
        if (camera.y > WORLD_HEIGHT - camera.h) camera.y = WORLD_HEIGHT - camera.h;

        // --- Очистка и отрисовка ---
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
        SDL_RenderClear(renderer);

        // Отрисуем игрока (с учётом смещения камеры)
        SDL_Rect playerRect = {player.x - camera.x, player.y - camera.y, player.w, player.h};
        SDL_SetRenderDrawColor(renderer, 255, 255, 0, 255);
        SDL_RenderFillRect(renderer, &playerRect);

        // Пример: “земля”
        SDL_Rect ground = {0 - camera.x, 400 - camera.y, WORLD_WIDTH, 50};
        SDL_SetRenderDrawColor(renderer, 100, 200, 100, 255);
        SDL_RenderFillRect(renderer, &ground);

        SDL_RenderPresent(renderer);
        SDL_Delay(16);
    }

    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    return 0;
}
