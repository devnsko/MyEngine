#include <SDL2/SDL_stdinc.h>

struct TimeManager {
    static Uint64 lastTicks;
    // static double deltaTime;
    static double perfFreq;
    static double dt;
    static void InitTick();
    static void UpdateTick();
};