#pragma once
#include <SDL2/SDL.h>
#include <vector>

struct Renderer;  // forward declaration

// Draw a filled rectangle using SDL
void drawRect(SDL_Renderer* r, float x, float y, float w, float h);

// Main render loop for all renderers
void RenderEngine(SDL_Renderer* ren);
