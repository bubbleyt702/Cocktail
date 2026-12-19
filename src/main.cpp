#include <time.h>
extern "C" int nanosleep(const struct timespec* requested, struct timespec* remaining);
#include <SDL2/SDL.h>
#include <orbis/Pad.h>
#include <orbis/UserService.h>
#include "component_runtime.h"
#include "jni_compat.h"
#include "graphics_backend.h"
#include <algorithm>
#include <cstdio>
#include <cstring>
#include <string>

static constexpr int WIDTH = 1280;
static constexpr int HEIGHT = 720;
static SDL_Renderer* renderer = nullptr;
static cocktail::GraphicsBackend graphics;

static void logLine(const char* message) {
    FILE* file = std::fopen("/data/Cocktail.log", "a");
    if (file) { std::fprintf(file, "%s\n", message); std::fclose(file); }
}

static void fill(int x, int y, int w, int h, SDL_Color c) {
    graphics.setDrawColor(c);
    SDL_Rect rect{x, y, w, h};
    graphics.fillRect(rect);
}

static void drawText(const std::string& value, int x, int y, int scale, SDL_Color color) {
    static const unsigned char font[37][7] = {
        {0,0,0,0,0,0,0},
        {14,17,17,31,17,17,17},{30,17,17,30,17,17,30},{14,17,16,16,16,17,14},
        {30,17,17,17,17,17,30},{31,16,16,30,16,16,31},{31,16,16,30,16,16,16},
        {14,17,16,23,17,17,15},{17,17,17,31,17,17,17},{14,4,4,4,4,4,14},
        {7,2,2,2,18,18,12},{17,18,20,24,20,18,17},{16,16,16,16,16,16,31},
        {17,27,21,21,17,17,17},{17,25,21,19,17,17,17},{14,17,17,17,17,17,14},
        {30,17,17,30,16,16,16},{14,17,17,17,21,18,13},{30,17,17,30,20,18,17},
        {15,16,16,14,1,1,30},{31,4,4,4,4,4,4},{17,17,17,17,17,17,14},
        {17,17,17,17,17,10,4},{17,17,17,21,21,21,10},{17,17,10,4,10,17,17},
        {17,17,10,4,4,4,4},{31,1,2,4,8,16,31},
        {14,17,19,21,25,17,14},{4,12,4,4,4,4,14},{14,17,1,2,4,8,31},
        {30,1,1,14,1,1,30},{2,6,10,18,31,2,2},{31,16,16,30,1,1,30},
        {14,16,16,30,17,17,14},{31,1,2,4,8,8,8},{14,17,17,14,17,17,14},
        {14,17,17,15,1,1,14}
    };
    for (size_t i = 0; i < value.size(); ++i) {
        char ch = value[i];
        if (ch >= 'a' && ch <= 'z') ch = static_cast<char>(ch - 32);
        int index = ch == ' ' ? 0 : (ch >= 'A' && ch <= 'Z' ? ch - 'A' + 1 :
                    (ch >= '0' && ch <= '9' ? ch - '0' + 27 : 0));
        for (int row = 0; row < 7; ++row) {
            for (int col = 0; col < 5; ++col) {
                if (font[index][row] & (1 << (4 - col))) {
                    fill(x + static_cast<int>(i) * 6 * scale + col * scale,
                         y + row * scale, scale, scale, color);
                }
            }
        }
    }
}

static void drawCocktailMark(int cx, int cy) {
    graphics.setDrawColor(SDL_Color{70, 190, 92, 255});
    SDL_Point top[] = {{cx-68,cy-54},{cx+42,cy-54},{cx+58,cy-42},{cx+48,cy+3},{cx+10,cy-5},{cx-4,cy-5},{cx-4,cy+5},{cx-56,cy-5}};
    graphics.drawLines(top, 8);
    graphics.setDrawColor(SDL_Color{37, 163, 116, 255});
    SDL_Point bottom[] = {{cx-56,cy+7},{cx-4,cy+17},{cx+10,cy+17},{cx+48,cy+9},{cx+38,cy+48},{cx+25,cy+58},{cx-48,cy+58},{cx-62,cy+45},{cx-56,cy+7}};
    graphics.drawLines(bottom, 9);
    fill(cx-5, cy-12, 28, 28, SDL_Color{244,247,249,255});
}

static void drawUI(int selected, bool padConnected, bool keyboardSeen, size_t loadedComponents, size_t totalComponents, bool jniReady, const cocktail::GraphicsMetrics& metrics, bool graphicsTestsPassed) {
    fill(0, 0, WIDTH, HEIGHT, SDL_Color{247,249,247,255});
    fill(0, 0, WIDTH, 76, SDL_Color{255,255,255,255});
    fill(0, 74, WIDTH, 2, SDL_Color{226,231,227,255});
    drawCocktailMark(105, 150);
    drawText("COCKTAIL", 190, 118, 5, SDL_Color{25,31,28,255});
    drawText("ROBLOX COMPATIBILITY RUNTIME", 193, 165, 2, SDL_Color{92,105,96,255});
    drawText("COMPATIBILITY FOUNDATION  V0.2", 72, 260, 2, SDL_Color{45,129,75,255});

    const char* labels[] = {"ROBLOX CLIENT", "RUNTIME STATUS", "SETTINGS", "EXIT"};
    const char* details[] = {"CLIENT SUPPORT IS NOT IMPLEMENTED YET", "SDL2 RENDERER AND INPUT FOUNDATION", "INPUT AND DISPLAY INFORMATION", "CLOSE COCKTAIL"};
    for (int i = 0; i < 4; ++i) {
        int y = 315 + i * 76;
        bool active = i == selected;
        fill(72, y, 1136, 60, active ? SDL_Color{225,244,229,255} : SDL_Color{255,255,255,255});
        fill(72, y, active ? 6 : 2, 60, active ? SDL_Color{55,174,94,255} : SDL_Color{225,231,226,255});
        drawText(labels[i], 100, y + 12, 2, SDL_Color{28,40,32,255});
        drawText(details[i], 500, y + 20, 1, SDL_Color{105,117,108,255});
    }
    fill(72, 650, 1136, 1, SDL_Color{222,228,223,255});
    drawText("DPAD OR ARROWS  MOVE    CROSS OR ENTER  SELECT    CIRCLE OR ESC  BACK", 72, 674, 1, SDL_Color{95,108,98,255});
    drawText(padConnected ? "CONTROLLER: CONNECTED" : "CONTROLLER: NOT DETECTED", 900, 105, 1, SDL_Color{68,133,84,255});
    drawText(keyboardSeen ? "USB KEYBOARD: DETECTED" : "USB KEYBOARD: WAITING", 900, 125, 1, SDL_Color{104,116,106,255});
    drawText("PS4 MODULES: " + std::to_string(loadedComponents) + "/" + std::to_string(totalComponents), 900, 145, 1, SDL_Color{104,116,106,255});
    drawText(jniReady ? "JNI: VM ATTACHED" : "JNI: NO ANDROID VM", 900, 165, 1, SDL_Color{104,116,106,255});
    drawText(graphicsTestsPassed ? "GRAPHICS TESTS: PASS" : "GRAPHICS TESTS: FAIL", 900, 185, 1, SDL_Color{68,133,84,255});
    drawText("FPS: " + std::to_string(static_cast<int>(metrics.fps)) + " AVG MS: " + std::to_string(static_cast<int>(metrics.averageFrameMs * 10.0) / 10.0), 900, 205, 1, SDL_Color{104,116,106,255});
}

int main(int, char**) {
    logLine("Cocktail entry");
    if (SDL_Init(SDL_INIT_VIDEO | SDL_INIT_EVENTS | SDL_INIT_GAMECONTROLLER) != 0) {
        logLine(SDL_GetError());
        for (;;) SDL_Delay(1000);
    }

    OrbisUserServiceInitializeParams params{};
    params.priority = ORBIS_KERNEL_PRIO_FIFO_LOWEST;
    int userId = -1;
    sceUserServiceInitialize(&params);
    sceUserServiceGetInitialUser(&userId);
    scePadInit();
    int padHandle = userId >= 0 ? scePadOpen(userId, ORBIS_PAD_PORT_TYPE_STANDARD, 0, nullptr) : -1;

    SDL_Window* window = SDL_CreateWindow("Cocktail", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                          WIDTH, HEIGHT, SDL_WINDOW_FULLSCREEN_DESKTOP);
    if (!window) window = SDL_CreateWindow("Cocktail", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                                           WIDTH, HEIGHT, SDL_WINDOW_SHOWN);
    if (!window) { logLine(SDL_GetError()); for (;;) SDL_Delay(1000); }

    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer) renderer = SDL_CreateRenderer(window, -1, 0);
    if (!renderer) { logLine(SDL_GetError()); for (;;) SDL_Delay(1000); }
    SDL_RenderSetLogicalSize(renderer, WIDTH, HEIGHT);
    if (!graphics.initialize(renderer)) logLine("Graphics backend initialization failed");
    cocktail::GraphicsTestResult graphicsResults[4]{};
    size_t graphicsTestCount = 0;
    const bool graphicsTestsPassed = graphics.runRenderingTests(graphicsResults, 4, graphicsTestCount);
    for (size_t i = 0; i < graphicsTestCount; ++i) {
        std::string message = std::string("Graphics test ") + graphicsResults[i].name + ": " +
                              (graphicsResults[i].passed ? "PASS — " : "FAIL — ") + graphicsResults[i].detail;
        logLine(message.c_str());
    }
    logLine(graphics.rendererInfo().name ? graphics.rendererInfo().name : "Renderer name unavailable");

    cocktail::ComponentRuntime components;
    cocktail::jni::JniBridge jni;
    if (!components.loadManifest("/data/Cocktail/components/manifest.txt")) {
        logLine(components.lastError().c_str());
    }
    logLine("v0.2 component runtime initialized");
    logLine("JNI bridge initialized; ART/Android VM is not present");

    int selected = 0;
    bool running = true, keyboardSeen = false;
    uint32_t previousButtons = 0;
    while (running) {
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) running = false;
            if (event.type == SDL_KEYDOWN) {
                keyboardSeen = true;
                switch (event.key.keysym.sym) {
                    case SDLK_UP: case SDLK_w: selected = (selected + 3) % 4; break;
                    case SDLK_DOWN: case SDLK_s: selected = (selected + 1) % 4; break;
                    case SDLK_RETURN: case SDLK_SPACE:
                        if (selected == 3) running = false;
                        break;
                    case SDLK_ESCAPE: running = false; break;
                    default: break;
                }
            }
        }

        OrbisPadData data{};
        bool connected = padHandle >= 0 && scePadReadState(padHandle, &data) == 0;
        if (connected) {
            uint32_t pressed = data.buttons & ~previousButtons;
            previousButtons = data.buttons;
            if (pressed & ORBIS_PAD_BUTTON_UP) selected = (selected + 3) % 4;
            if (pressed & ORBIS_PAD_BUTTON_DOWN) selected = (selected + 1) % 4;
            if ((pressed & ORBIS_PAD_BUTTON_CROSS) && selected == 3) running = false;
            if (pressed & ORBIS_PAD_BUTTON_CIRCLE) selected = 0;
            if (pressed & ORBIS_PAD_BUTTON_OPTIONS) running = false;
        } else {
            previousButtons = 0;
        }

        graphics.beginFrame();
        drawUI(selected, connected, keyboardSeen, components.loadedCount(), components.componentCount(), jni.info().managedRuntimeAttached, graphics.metrics(), graphicsTestsPassed);
        graphics.present();
        SDL_Delay(16);
    }

    components.unloadAll();
    if (padHandle >= 0) scePadClose(padHandle);
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();
    logLine("Cocktail exit");
    for (;;) SDL_Delay(1000);
    return 0;
}
