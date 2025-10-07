// minimal_mario.cpp
// Minimal "Mario" using geometry with SDL2.
// Single-file example: player made of rectangles + a circle (eye).
// Controls: ←/→ or A/D, Jump: Space/W/Up, Quit: Esc or window close.

#include <SDL2/SDL.h>
#include <vector>
#include <algorithm>
#include <cmath>
#include <iostream>

using namespace std;

const int WINDOW_W = 800;
const int WINDOW_H = 600;
const float GRAVITY = 1500.0f;   // px/s^2
const float MOVE_SPEED = 240.0f; // px/s
const float JUMP_SPEED = 650.0f; // initial jump velocity

// SDL_Rect gCamera = {0, 0, WINDOW_W, WINDOW_H};

struct Vec2 { float x, y; };
struct Rect { float x, y, w, h; };
struct Color { float r, g, b; };

inline Vec2 operator+(const Vec2& a, const Vec2& b) {
    return {a.x + b.x, a.y + b.y};
}
inline Vec2 operator-(const Vec2& a, const Vec2& b) {
    return {a.x - b.x, a.y - b.y};
}
inline Vec2 operator*(const Vec2& v, float s) {
    return {v.x * s, v.y * s};
}
inline Vec2 operator*(float s, const Vec2& v) {
    return {v.x * s, v.y * s};
}
inline Vec2 operator/(const Vec2& v, float s) {
    return {v.x / s, v.y / s};
}

struct Object;
struct Layer;
struct Player;
struct Camera;
struct Map;
struct MapTile;

struct Object {
    Vec2 pos;
    std::vector<Object*> children;
    Object* parent;

    void AddChild(Object* child) {
        children.push_back(child);
        child->parent = this;
    }

    void AddChildren(std::initializer_list<Object*> children) {
        for (Object* obj : children) AddChild(obj);
    }

    void printTree(int level = 0) {
        std::cout << std::string(level, '|') << " " << typeid(*this).name() << "\n";
        if (this->children.empty()) return;
        for (Object* el : this->children ) {
            el->printTree(level+1);
        }
    }

    void SetParent(Object* parent) {
        parent->AddChild(this);
    }
};

struct Layer : Object {
    bool collisions;
    int index;
    static int layerCount;

    Layer() : collisions(false), index(layerCount++) {}
    Layer(bool collisions) : collisions(collisions), index(layerCount++) {}
    Layer(int index, bool collisions) : collisions(collisions), index(index) {}
};

struct Player : Object {
    Vec2 vel;
    float w, h;
    bool onGround;
    // draw state (simple two-frame run)
    int frame;
    float frameTimer;
};

struct Camera : Object {
    float w, h;
    Vec2 offset;
    Vec2 vel;
};

struct Map : Object {
    Vec2 tileSize;
    std::vector<MapTile*> tiles;
};

struct MapTile {
    Map* parent;
    Vec2 index;
    float w, h;
    Color color;
    // TODO: texture
};

int Layer::layerCount = 0;

void smoothDampCamera(Vec2& cam, Vec2 target, Vec2& vel,
                float smoothTime, float dt)
{
    if (smoothTime < 1e-4f) { cam = target; vel = {0,0}; return; }

    float omega = 2.0f / smoothTime;
    float x = omega * dt;
    float exp = 1.0f / (1.0f + x + 0.48f*x*x + 0.235f*x*x*x);

    Vec2 change = cam - target;
    Vec2 temp = (vel + change * omega) * dt;

    vel = (vel - temp * omega) * exp;
    cam = target + (change + temp) * exp;
}


static void drawRect(SDL_Renderer* r, float x, float y, float w, float h) {
    SDL_Rect rr{ int(std::round(x)), int(std::round(y)), int(std::round(w)), int(std::round(h)) };
    SDL_RenderFillRect(r, &rr);
}

static void drawRectWithCameraOffset(SDL_Renderer* r, float x, float y, float w, float h, Camera camera){
    x -= camera.pos.x + camera.offset.x;
    y -= camera.pos.y + camera.offset.y;
    drawRect(r, x, y, w, h);
}

// filled circle (mid-sized) - simple midpoint circle fill (not highly optimized but fine for demo)
static void drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int radius) {
    for (int dy = -radius; dy <= radius; ++dy) {
        int dxLimit = (int)std::floor(std::sqrt(radius*radius - dy*dy));
        SDL_RenderDrawLine(renderer, cx - dxLimit, cy + dy, cx + dxLimit, cy + dy);
    }
}

static void drawFilledCircleWithCameraOffset(SDL_Renderer* renderer, int cx, int cy, int radius, Camera camera) {
    cx -= camera.pos.x + camera.offset.x;
    cy -= camera.pos.y + camera.offset.y;
    drawFilledCircle(renderer, cx, cy, radius);
}

static bool aabbOverlap(const Rect& a, const Rect& b) {
    return !(a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y || b.y + b.h <= a.y);
}

// Slide the player out of collision and set vertical/horizontal adjustments.
// Simple AABB resolution: check previous position along each axis separately.
static void resolveCollision(Player& p, const Rect& platform, const Vec2& prevPos) {
    Rect pr{ p.pos.x, p.pos.y, p.w, p.h };
    Rect prevRect{ prevPos.x, prevPos.y, p.w, p.h };
    // If intersecting now
    if (!aabbOverlap(pr, platform)) return;

    // Compute penetration on both axes
    float overlapLeft  = (pr.x + pr.w) - platform.x;
    float overlapRight = (platform.x + platform.w) - pr.x;
    float overlapTop   = (pr.y + pr.h) - platform.y;
    float overlapBottom= (platform.y + platform.h) - pr.y;

    // If previous position was to the left or right, resolve horizontally first
    if (prevRect.x + prevRect.w <= platform.x) {
        // came from left
        p.pos.x = platform.x - p.w - 0.001f;
        p.vel.x = 0;
    } else if (prevRect.x >= platform.x + platform.w) {
        // came from right
        p.pos.x = platform.x + platform.w + 0.001f;
        p.vel.x = 0;
    } else if (prevRect.y + prevRect.h <= platform.y) {
        // landed on top
        p.pos.y = platform.y - p.h - 0.001f;
        p.vel.y = 0;
        p.onGround = true;
    } else if (prevRect.y >= platform.y + platform.h) {
        // hit from below
        p.pos.y = platform.y + platform.h + 0.001f;
        p.vel.y = 0;
    } else {
        // fallback: choose smallest penetration
        float minPen = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});
        if (minPen == overlapLeft) { p.pos.x = platform.x - p.w - 0.001f; p.vel.x = 0; }
        else if (minPen == overlapRight) { p.pos.x = platform.x + platform.w + 0.001f; p.vel.x = 0; }
        else if (minPen == overlapTop) { p.pos.y = platform.y - p.h - 0.001f; p.vel.y = 0; p.onGround = true; }
        else { p.pos.y = platform.y + platform.h + 0.001f; p.vel.y = 0; }
    }
}

int main(int argc, char** argv) {
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_TIMER) != 0) {
        std::cerr << "SDL_Init error: " << SDL_GetError() << "\n";
        return 1;
    }

    SDL_Window* win = SDL_CreateWindow("Minimal Mario (Geometry)", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, WINDOW_W, WINDOW_H, SDL_WINDOW_SHOWN);
    if (!win) {
        std::cerr << "CreateWindow error: " << SDL_GetError() << "\n";
        SDL_Quit();
        return 1;
    }
    SDL_Renderer* ren = SDL_CreateRenderer(win, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!ren) {
        std::cerr << "CreateRenderer error: " << SDL_GetError() << "\n";
        SDL_DestroyWindow(win);
        SDL_Quit();
        return 1;
    }

    Object root;
    Layer layer_base;
    Layer layer_ground = Layer(true);
    Layer layer_player = Layer(true);
    Layer layer_ui;

    root.AddChildren({ &layer_base, &layer_ground, &layer_player, &layer_ui});

    Camera camera;
    layer_base.AddChild(&camera);
    
    camera.h = WINDOW_H;
    camera.w = WINDOW_W;
    camera.pos = {0, 0};
    camera.offset = {-camera.w/2.0f, -camera.h/2.0f};

    // Create Map
    Map map;
    layer_ground.AddChild(&map);

    // TODO: MAP

    // Create a simple level with platforms
    std::vector<Rect> platforms;
    platforms.push_back({0, WINDOW_H - 40, (float)WINDOW_W, 40}); // ground
    platforms.push_back({160, WINDOW_H - 160, 200, 20});
    platforms.push_back({420, WINDOW_H - 260, 160, 20});
    platforms.push_back({620, WINDOW_H - 360, 120, 20});
    platforms.push_back({40, WINDOW_H - 300, 110, 20});

    Player player;
    player.w = 36; player.h = 48;
    player.pos = {80.0f, (float)WINDOW_H - 40 - player.h}; // on ground
    player.vel = {0,0};
    player.onGround = true;
    player.frame = 0;
    player.frameTimer = 0.0f;

    bool running = true;
    Uint64 lastTicks = SDL_GetPerformanceCounter();
    const double perfFreq = (double)SDL_GetPerformanceFrequency();

    while (running) {
        SDL_Event ev;
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) running = false;
            if (ev.type == SDL_KEYDOWN && ev.key.keysym.sym == SDLK_ESCAPE) running = false;
        }

        // timing
        Uint64 now = SDL_GetPerformanceCounter();
        double dt = (now - lastTicks) / perfFreq;
        lastTicks = now;
        if (dt > 0.05) dt = 0.05; // clamp for large hiccups

        // Input
        const Uint8* ks = SDL_GetKeyboardState(NULL);
        float move = 0.0f;
        if (ks[SDL_SCANCODE_LEFT] || ks[SDL_SCANCODE_A]) move -= 1.0f;
        if (ks[SDL_SCANCODE_RIGHT] || ks[SDL_SCANCODE_D]) move += 1.0f;

        // Horizontal movement
        player.vel.x = move * MOVE_SPEED;

        // Jump
        if ((ks[SDL_SCANCODE_SPACE] || ks[SDL_SCANCODE_W] || ks[SDL_SCANCODE_UP]) && player.onGround) {
            player.vel.y = -JUMP_SPEED;
            player.onGround = false;
        }

        // Apply gravity
        player.vel.y += GRAVITY * (float)dt;

        // Integrate position
        Vec2 prevPos = player.pos;
        player.pos.x += player.vel.x * (float)dt;
        player.pos.y += player.vel.y * (float)dt;

        // Basic world bounds
        // if (player.pos.x < 0) { player.pos.x = 0; player.vel.x = 0; }
        // if (player.pos.x + player.w > WINDOW_W) { player.pos.x = WINDOW_W - player.w; player.vel.x = 0; }
        // if (player.pos.y + player.h > WINDOW_H) {
        //     player.pos.y = WINDOW_H - player.h;
        //     player.vel.y = 0;
        //     player.onGround = true;
        // }

        // Reset ground flag; will re-set during collision resolution if standing on something
        player.onGround = false;

        // Collision — resolve individually (naive but fine for demo)
        for (const Rect& plat : platforms) {
            Rect pr{ player.pos.x, player.pos.y, player.w, player.h };
            if (aabbOverlap(pr, plat)) {
                resolveCollision(player, plat, prevPos);
            }
        }

        // Simple animation frame (for "legs" movement)
        player.frameTimer += (float)dt;
        if (player.frameTimer > 0.12f) {
            player.frame = (player.frame + 1) & 1;
            player.frameTimer = 0.0f;
        }

        // Calculate Camera View
        // camera.x = player.pos.x + player.w / 2 - WINDOW_W / 2;
        // camera.y = player.pos.y + player.h / 2 - WINDOW_H / 2;
        smoothDampCamera(camera.pos, player.pos, camera.vel, 0.3f, dt);
        // cout << "camera( x: " << camera.pos.x << ", y: " << camera.pos.y << ")" << endl;
        // cout << "player( x: " << player.pos.x << ", y: " << player.pos.y << ")" << endl;

        // Rendering
        SDL_SetRenderDrawColor(ren, 120, 200, 255, 255); // sky-ish
        SDL_RenderClear(ren);

        // Draw platforms (stone)
        SDL_SetRenderDrawColor(ren, 120, 110, 100, 255);
        for (const Rect& p : platforms) drawRectWithCameraOffset(ren, p.x, p.y, p.w, p.h, camera);

        // Draw a simple background horizon shadow
        SDL_SetRenderDrawBlendMode(ren, SDL_BLENDMODE_BLEND);
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 30);
        drawRectWithCameraOffset(ren, 0, WINDOW_H - 40, WINDOW_W, 6, camera);

        // Draw "Mario" using primitive geometry
        float x = player.pos.x;
        float y = player.pos.y;
        // body (red shirt)
        SDL_SetRenderDrawColor(ren, 180, 25, 25, 255);
        drawRectWithCameraOffset(ren, x + 4, y + 18, player.w - 8, player.h - 18, camera);

        // overalls (blue)
        SDL_SetRenderDrawColor(ren, 35, 90, 170, 255);
        // bib
        drawRectWithCameraOffset(ren, x + 4, y + 18, player.w - 8, (player.h - 18) * 0.45f, camera);
        // straps
        drawRectWithCameraOffset(ren, x + 8, y + 16, 6, 8, camera);
        drawRectWithCameraOffset(ren, x + player.w - 8 - 6, y + 16, 6, 8, camera);

        // legs (two rectangles, animate slightly)
        float legOffset = (player.frame == 0) ? -2.0f : 2.0f;
        drawRectWithCameraOffset(ren, x + 6 + legOffset, y + player.h - 14, 10, 12, camera);
        drawRectWithCameraOffset(ren, x + player.w - 16 - legOffset, y + player.h - 14, 10, 12, camera);

        // shoes (dark)
        SDL_SetRenderDrawColor(ren, 40, 30, 20, 255);
        drawRectWithCameraOffset(ren, x + 4 + legOffset, y + player.h - 6, 14, 6, camera);
        drawRectWithCameraOffset(ren, x + player.w - 18 - legOffset, y + player.h - 6, 14, 6, camera);

        // head (skin)
        SDL_SetRenderDrawColor(ren, 240, 200, 160, 255);
        drawRectWithCameraOffset(ren, x + 6, y + 2, player.w - 12, 18, camera);

        // hat (red top)
        SDL_SetRenderDrawColor(ren, 180, 25, 25, 255);
        drawRectWithCameraOffset(ren, x + 4, y - 4, player.w - 8, 10, camera);
        // hat brim
        drawRectWithCameraOffset(ren, x + 2, y + 6, player.w - 4, 4, camera);

        // eye (simple filled circle)
        SDL_SetRenderDrawColor(ren, 30, 30, 30, 255);
        int eyeX = int(std::round(x + player.w*0.6f));
        int eyeY = int(std::round(y + 12));
        drawFilledCircleWithCameraOffset(ren, eyeX, eyeY, 2, camera);

        // moustache (three small dark rectangles)
        SDL_SetRenderDrawColor(ren, 40, 30, 20, 255);
        drawRectWithCameraOffset(ren, x + 8, y + 12, 8, 3, camera);
        drawRectWithCameraOffset(ren, x + 16, y + 13, 8, 3, camera);
        drawRectWithCameraOffset(ren, x + 24, y + 12, 6, 3, camera);

        // simple shadow under player
        SDL_SetRenderDrawColor(ren, 0, 0, 0, 80);
        float shadowW = player.w * 0.9f;
        drawRectWithCameraOffset(ren, x + (player.w - shadowW)/2.0f, player.pos.y + player.h + 4, shadowW, 6, camera);

        SDL_RenderPresent(ren);
    }

    root.printTree();

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
