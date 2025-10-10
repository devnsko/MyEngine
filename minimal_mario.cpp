#include <string>        // for std::string
#include <utility>       // for std::move
#include <SDL2/SDL.h>
#include <vector>
#include <memory>
#include <algorithm>
#include <cmath>
#include <iostream>
#include <typeinfo>
#include <initializer_list>

using namespace std;

const int WINDOW_W = 800;
const int WINDOW_H = 600;

struct Vec2 { float x, y; };
struct Vec3 { float x, y, z; };
struct Rect { 
    float x, y, w, h; 
    Rect(float x, float y, float w, float h) : x(x), y(y), w(w), h(h) {}
};

struct Bounds { 
    Vec2 size, offset; 
    Bounds(Vec2 size = {1, 1}, Vec2 offset = {0, 0}) : size(size), offset(offset) {}
};

struct Color { 
    float r, g, b, a;
    Color() : a(255) {}
    Color(float r, float g, float b) : r(r), g(g), b(b), a(255) {}
    Color(float r, float g, float b, float a) : r(r), g(g), b(b), a(a) {}
};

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
struct Camera;
struct MapTile;
struct TileType;
struct Renderer;
struct RectRenderer;


struct Map;

struct MapRenderer;

struct Script;
struct Transform;
struct Component;

vector<Renderer*> render_list;
vector<Script*> script_list;
SDL_Renderer* gRen;


static void drawRect(SDL_Renderer* r, float x, float y, float w, float h) {
    SDL_Rect rr{ int(std::round(x)), int(std::round(y)), int(std::round(w)), int(std::round(h)) };
    SDL_RenderFillRect(r, &rr);
}

struct Component {
    Object* object = nullptr;

    void setObject(Object* obj) {
        object = obj;
    }
    void removeComponent() {
        object = nullptr;
        delete this;
    }

    bool enabled = true;
    bool isEnabled() const { return enabled; }
    void enable(bool enable) { enabled = enable; }
    virtual ~Component() = default;
    virtual void onAddedComponent() {}
};

struct Script : Component {
    virtual void Init() {}
    virtual void EarlyInit() {}
    virtual void LateInit() {}
    virtual void Cycle() {}
    virtual void EarlyCycle() {}
    virtual void LateCycle() {}

    void onAddedComponent() {
        script_list.push_back(this);
    }
};

struct Transform : Component {
    Vec2 pos;
    Vec2 scale;
    Vec2 rotate;

    Transform() : pos({0, 0}), scale({1, 1}), rotate({0, 0}) {}
    Transform(Vec2 pos = {0, 0}, Vec2 scale = {1, 1}, Vec2 rotate = {0, 0}) : pos(pos), scale(scale), rotate(rotate) {}

    // in (x%, y%) for example: (50%, 100%) -> center down 
    // (0%, 0%) left up
    // (0%, 100%) left down
    // (100%, 0%) right up
    // (100%, 100%) right down
    // Vec2 pivot; 
};

struct Collider : Component {
    bool trigger = false;
    virtual ~Collider() = default;
};

struct BoxCollider : Collider {
    Bounds bounds;
    BoxCollider() : bounds({1, 1}, {0, 0}) {}
};

struct Renderer : Component {
    virtual void render() = 0;
    virtual ~Renderer() = default;
    SDL_Renderer* ren = gRen;

    void onAddedComponent() {
        render_list.push_back(this);
    }
};

struct RectRenderer : Renderer {
    Rect* rect;
    Color color;

    RectRenderer() : rect(new Rect(0, 0, 1, 1)), color(Color(255, 255, 255, 255)) {}

    RectRenderer(Rect* rect, Color color) : 
    rect(rect), color(color) {
        this->ren = gRen;
    }

    void render() {
        SDL_SetRenderDrawColor(ren, color.r, color.g, color.b, color.a);
        drawRect(ren, rect->x, rect->y, rect->w, rect->h);
    }
};


struct Object {
    virtual ~Object() {}

    Transform transform;
    vector<Component*> components;
    vector<Object*> children;
    Object* parent;

    Object() : transform({0, 0}, {1, 1}, {0, 0}), parent(nullptr) {
        components.push_back(&transform);
        initComponents();
    }

    void AddChild(Object* child) {
        children.push_back(child);
        child->parent = this;
    }

    void initComponents() {}

    void addComponent(Component* component) {
        components.push_back(component);
        component->setObject(this);
        component->onAddedComponent();
    }

    template <typename T>
    T* getComponent() {
        for (Component* c : components) {
            if (T* casted = dynamic_cast<T*>(c)) {
                return casted;
            }
        }
        return nullptr;
    }

    template <typename T>
    vector<T*> getComponents() {
        vector<T*> castedComponents;
        for (Component* c : components) {
            if (T* casted = dynamic_cast<T*>(c)) {
                castedComponents.push_back(casted);
            }
        }
        return castedComponents;
    }

    void AddChildren(std::initializer_list<Object*> children) {
        for (Object* obj : children) AddChild(obj);
    }

    void SetParent(Object* parent) {
        parent->AddChild(this);
    }

    // Test
    void printTree(int level = 0) {
        std::cout << std::string(level, '|') << " " << typeid(*this).name() << "\n";
        if (this->children.empty()) return;
        for (Object* el : this->children ) {
            el->printTree(level+1);
        }
    }
};

struct Meta {
    virtual ~Meta() = default;
};

struct Layer : Object {
    bool collisions;
    int index;
    static int layerCount;

    Layer() : collisions(false), index(layerCount++) {}
    Layer(bool collisions) : collisions(collisions), index(layerCount++) {}
    Layer(int index, bool collisions) : collisions(collisions), index(index) {}
};

struct Camera : Object {
    float w, h;
    Vec2 vel;
};

struct Platform : Object {
    float w, h;
    Color color;
    BoxCollider collider;
    RectRenderer renderer;
    Rect* rect;

    Platform() {
        w = 50;
        h = 50;
        color = Color(50, 50, 50);
        initComponents(true);
    }
    
    Platform(Vec2 pos = {0, 0},
             float w = 50, float h = 50,
             Color color = Color(50, 50, 50),
             bool hasCollider = true)
        : w(w), h(h), color(color)
    {
        this->transform.pos = pos;
        initComponents(hasCollider);
    }

    void initComponents(bool hasCollider) {
        collider = BoxCollider();
        collider.enable(hasCollider);
        addComponent(&collider);
        rect = new Rect(transform.pos.x, transform.pos.y, w, h);
        renderer = RectRenderer(rect, color);
        addComponent(&renderer);
    }
};

struct TileType {
    Color color;
    float w, h;

    TileType(Color c, float w = 0, float h = 0) : color(c), w(w), h(h) {}
};

struct MapTile {
    Map* parent;
    Vec2 index;
    TileType* type;
    // TODO: texture

    MapTile(Map* map, Vec2 index) : parent(map), index(index) {}
};

struct Map : Object {
    Vec2 pos;
    Vec2 tileSize;
    vector<unique_ptr<MapTile>> tiles;
    MapRenderer* renderer;

    Map() = default;

    void initRenderer() {
        // renderer = &MapRenderer(this);
        // addComponent(renderer);
    }

    void addTile(unique_ptr<MapTile> tile) {
        tiles.push_back(move(tile));
    }

    MapTile* getTile(int index) {
        return tiles[index].get();
    }

    void loadTiles(string& scheme, vector<TileType*>& types) {
        float x = 0, y = 0;
        for (char ch : scheme) {
            if (ch == '\n') { y++; x = 0; continue; }

            else if (ch < '1' || ch > '9') {
                if (ch != '0' ) 
                    cout << "invalid symbol: " << ch << endl;
                x++;
                continue;
            }
            Vec2 pos = {y, x++};
            auto newTile = make_unique<MapTile>(this, pos);
            if (ch > '0') newTile->type = types[ch - '1'];
            tiles.push_back(move(newTile));
        }
    }
};

struct MapRenderer : Renderer {
    Map* map;
    MapRenderer() {
        this->ren = gRen;
    }
    MapRenderer(Map* map) : map(map) {
        this->ren = gRen;
    }

    void render() override {
        for (auto& tile : map->tiles) {
            auto& type = *tile->type;
            SDL_SetRenderDrawColor(ren, type.color.r, type.color.g, type.color.b, type.color.a);
            drawRect(ren,
                     tile->index.x * map->tileSize.x + map->pos.x,
                     tile->index.y * map->tileSize.y + map->pos.y,
                     type.w == 0 ? map->tileSize.x : type.w,
                     type.h == 0 ? map->tileSize.y : type.h);
        }
    }
};

int Layer::layerCount = 0;

void RenderEngine(SDL_Renderer* ren, vector<Renderer*>* list) {
    SDL_SetRenderDrawColor(ren, 50, 255, 255, 255);
    SDL_RenderClear(ren);
    for (Renderer* renderer : *list) {
        renderer->render();
    }
    SDL_RenderPresent(ren);
}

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

// static void drawRectWithCameraOffset(SDL_Renderer* r, float x, float y, float w, float h, Camera camera){
//     x -= camera.transform.pos.x + camera.w / 2.0f;
//     y -= camera.transform.pos.y + camera.h / 2.0f;
//     drawRect(r, x, y, w, h);
// }

// // filled circle (mid-sized) - simple midpoint circle fill (not highly optimized but fine for demo)
// static void drawFilledCircle(SDL_Renderer* renderer, int cx, int cy, int radius) {
//     for (int dy = -radius; dy <= radius; ++dy) {
//         int dxLimit = (int)std::floor(std::sqrt(radius*radius - dy*dy));
//         SDL_RenderDrawLine(renderer, cx - dxLimit, cy + dy, cx + dxLimit, cy + dy);
//     }
// }

// static void drawFilledCircleWithCameraOffset(SDL_Renderer* renderer, int cx, int cy, int radius, Camera camera) {
//     cx -= camera.transform.pos.x + camera.w / 2.0f;
//     cy -= camera.transform.pos.y + camera.h / 2.0f;
//     drawFilledCircle(renderer, cx, cy, radius);
// }

// static bool aabbOverlap(const Rect& a, const Rect& b) {
//     return !(a.x + a.w <= b.x || b.x + b.w <= a.x || a.y + a.h <= b.y || b.y + b.h <= a.y);
// }

// static void findAllColliders(vector<Collider*>& colliders, Object* obj) {
//     if (Collider* col = dynamic_cast<Collider*>(obj)) {
//         if (col && col->collider) 
//             colliders.push_back(col);
//     }
    
//     for (Object* child : obj->children) {
//         findAllColliders(colliders, child);
//     }
// }

// Slide the player out of collision and set vertical/horizontal adjustments.
// Simple AABB resolution: check previous position along each axis separately.
// static void resolveCollision(Player& p, const Rect& platform, const Vec2& prevPos) {
//     Rect pr{ p.pos.x, p.pos.y, p.w, p.h };
//     Rect prevRect{ prevPos.x, prevPos.y, p.w, p.h };
//     // If intersecting now
//     if (!aabbOverlap(pr, platform)) return;

//     // Compute penetration on both axes
//     float overlapLeft  = (pr.x + pr.w) - platform.x;
//     float overlapRight = (platform.x + platform.w) - pr.x;
//     float overlapTop   = (pr.y + pr.h) - platform.y;
//     float overlapBottom= (platform.y + platform.h) - pr.y;

//     // If previous position was to the left or right, resolve horizontally first
//     if (prevRect.x + prevRect.w <= platform.x) {
//         // came from left
//         p.pos.x = platform.x - p.w - 0.001f;
//         p.vel.x = 0;
//     } else if (prevRect.x >= platform.x + platform.w) {
//         // came from right
//         p.pos.x = platform.x + platform.w + 0.001f;
//         p.vel.x = 0;
//     } else if (prevRect.y + prevRect.h <= platform.y) {
//         // landed on top
//         p.pos.y = platform.y - p.h - 0.001f;
//         p.vel.y = 0;
//         p.onGround = true;
//     } else if (prevRect.y >= platform.y + platform.h) {
//         // hit from below
//         p.pos.y = platform.y + platform.h + 0.001f;
//         p.vel.y = 0;
//     } else {
//         // fallback: choose smallest penetration
//         float minPen = std::min({overlapLeft, overlapRight, overlapTop, overlapBottom});
//         if (minPen == overlapLeft) { p.pos.x = platform.x - p.w - 0.001f; p.vel.x = 0; }
//         else if (minPen == overlapRight) { p.pos.x = platform.x + platform.w + 0.001f; p.vel.x = 0; }
//         else if (minPen == overlapTop) { p.pos.y = platform.y - p.h - 0.001f; p.vel.y = 0; p.onGround = true; }
//         else { p.pos.y = platform.y + platform.h + 0.001f; p.vel.y = 0; }
//     }
// }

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
    gRen = ren;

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
    camera.transform.pos = {0, 0};

    // Create Map
    Map map;
    map.renderer = new MapRenderer(&map);
    map.addComponent(map.renderer);
    layer_ground.AddChild(&map);

    vector<TileType*> types = {
        new TileType(Color(50, 50, 50)),
        new TileType(Color(255, 255, 50)),
        new TileType(Color(50, 250, 250))
    };

    string level =  
        "00000000\n"
        "11111000\n"
        "00000000\n"
        "00000222\n"
        "00000222\n"
        "00000033\n"
        "00000000\n"
        "11220333\n";

    map.loadTiles(level, types);

    Color clr = Color(50, 50, 50, 255);

    // Create a simple level with platforms
    Object platforms;
    layer_ground.AddChild(&platforms);
    platforms.AddChildren({
        new Platform({0, WINDOW_H - 40}, (float)WINDOW_W, 40, clr, true),
        new Platform({160, WINDOW_H - 160}, 200, 20, clr, true),
        new Platform({420, WINDOW_H - 260}, 160, 20, clr, true),
        new Platform({620, WINDOW_H - 360}, 120, 20, clr, true),
        new Platform({40, WINDOW_H - 300}, 110, 20, clr, true)
    });

    // Player player;
    // player.w = 36; player.h = 48;
    // player.pos = {80.0f, (float)WINDOW_H - 40 - player.h}; // on ground
    // player.vel = {0,0};
    // player.onGround = true;
    // player.frame = 0;
    // player.frameTimer = 0.0f;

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

        // // Input
        // const Uint8* ks = SDL_GetKeyboardState(NULL);
        // float move = 0.0f;
        // if (ks[SDL_SCANCODE_LEFT] || ks[SDL_SCANCODE_A]) move -= 1.0f;
        // if (ks[SDL_SCANCODE_RIGHT] || ks[SDL_SCANCODE_D]) move += 1.0f;

        // // Horizontal movement
        // player.vel.x = move * MOVE_SPEED;

        // // Jump
        // if ((ks[SDL_SCANCODE_SPACE] || ks[SDL_SCANCODE_W] || ks[SDL_SCANCODE_UP]) && player.onGround) {
        //     player.vel.y = -JUMP_SPEED;
        //     player.onGround = false;
        // }

        // // Apply gravity
        // player.vel.y += GRAVITY * (float)dt;

        // // Integrate position
        // Vec2 prevPos = player.pos;
        // player.pos.x += player.vel.x * (float)dt;
        // player.pos.y += player.vel.y * (float)dt;

        // Basic world bounds
        // if (player.pos.x < 0) { player.pos.x = 0; player.vel.x = 0; }
        // if (player.pos.x + player.w > WINDOW_W) { player.pos.x = WINDOW_W - player.w; player.vel.x = 0; }
        // if (player.pos.y + player.h > WINDOW_H) {
        //     player.pos.y = WINDOW_H - player.h;
        //     player.vel.y = 0;
        //     player.onGround = true;
        // }

        // // Reset ground flag; will re-set during collision resolution if standing on something
        // player.onGround = false;

        // std::vector<Collider*> colliders;

        // // Collision — resolve individually (naive but fine for demo)
        // for (Object* obj : root.children) {
        //     if (Layer* layer = dynamic_cast<Layer*>(obj)) {
        //         if (layer && layer->collisions) {
        //             for (Object* child : layer->children) {
        //                 findAllColliders(colliders, child);
        //             }
        //         }
        //     }
        // }
        // for (const Collider* collider : colliders) {
        //     Rect pr{ player.pos.x, player.pos.y, player.w, player.h };
        //     Rect col{ collider->pos.x, collider->pox.y, collider->w, collider->h };
        //     if (aabbOverlap(pr, col)) {
        //         resolveCollision(player, col, prevPos);
        //     }
        // }

        // // Simple animation frame (for "legs" movement)
        // player.frameTimer += (float)dt;
        // if (player.frameTimer > 0.12f) {
        //     player.frame = (player.frame + 1) & 1;
        //     player.frameTimer = 0.0f;
        // }

        // // Calculate Camera View
        // // camera.x = player.pos.x + player.w / 2 - WINDOW_W / 2;
        // // camera.y = player.pos.y + player.h / 2 - WINDOW_H / 2;
        // smoothDampCamera(camera.pos, player.pos, camera.vel, 0.3f, dt);
        // // cout << "camera( x: " << camera.pos.x << ", y: " << camera.pos.y << ")" << endl;
        // // cout << "player( x: " << player.pos.x << ", y: " << player.pos.y << ")" << endl;

        // Rendering
        RenderEngine(ren, &render_list);
        cout << lastTicks << endl;
    }

    // root.printTree();

    SDL_DestroyRenderer(ren);
    SDL_DestroyWindow(win);
    SDL_Quit();
    return 0;
}
