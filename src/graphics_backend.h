#pragma once

#include <SDL2/SDL.h>
#include <cstddef>
#include <cstdint>
#include <string>

namespace cocktail {

struct GraphicsMetrics {
    double fps = 0.0;
    double averageFrameMs = 0.0;
    double maximumFrameMs = 0.0;
    uint64_t frames = 0;
    uint64_t drawCalls = 0;
};

struct GraphicsTestResult {
    const char* name;
    bool passed;
    const char* detail;
};

class GraphicsBackend {
public:
    bool initialize(SDL_Renderer* renderer);
    void beginFrame();
    void setDrawColor(SDL_Color color);
    bool fillRect(const SDL_Rect& rect);
    bool drawLines(const SDL_Point* points, int count);
    void present();
    void recordFrame();
    GraphicsMetrics metrics() const;
    const SDL_RendererInfo& rendererInfo() const;
    bool runRenderingTests(GraphicsTestResult* results, size_t capacity, size_t& count);

private:
    SDL_Renderer* renderer_ = nullptr;
    SDL_RendererInfo info_{};
    uint64_t frameStart_ = 0;
    uint64_t lastFrame_ = 0;
    uint64_t frameCount_ = 0;
    uint64_t drawCalls_ = 0;
    double totalFrameMs_ = 0.0;
    double maxFrameMs_ = 0.0;
    double fpsWindowMs_ = 0.0;
    uint64_t fpsWindowFrames_ = 0;
    double fps_ = 0.0;
};

}
