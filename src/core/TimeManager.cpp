#include "core/TimeManager.h"
#include <SDL2/SDL_timer.h>

Uint64 TimeManager::lastTicks = SDL_GetPerformanceCounter();
double TimeManager::perfFreq = (double)SDL_GetPerformanceFrequency();
double TimeManager::dt = 0;
// double TimeManager::deltaTime = 0;

void TimeManager::InitTick() {
    lastTicks = SDL_GetPerformanceCounter();
}

void TimeManager::UpdateTick() {
    // timing
    Uint64 now = SDL_GetPerformanceCounter();
    perfFreq = (double)SDL_GetPerformanceFrequency();
    dt = (now - lastTicks) / perfFreq;
    // deltaTime = ((now - lastTicks)*1000 / (double)SDL_GetPerformanceFrequency() );
    lastTicks = now;
    if (dt > 0.05) dt = 0.05;
}
