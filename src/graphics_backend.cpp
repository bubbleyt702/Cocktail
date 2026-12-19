#include <time.h>
extern "C" int nanosleep(const struct timespec* requested, struct timespec* remaining);
#include "graphics_backend.h"

#include <cstring>

namespace cocktail {

bool GraphicsBackend::initialize(SDL_Renderer* renderer) {
    renderer_ = renderer;
    if (!renderer_) return false;
    std::memset(&info_, 0, sizeof(info_));
    return SDL_GetRendererInfo(renderer_, &info_) == 0;
}

void GraphicsBackend::beginFrame() {
    frameStart_ = SDL_GetPerformanceCounter();
}

void GraphicsBackend::setDrawColor(SDL_Color color) {
    SDL_SetRenderDrawColor(renderer_, color.r, color.g, color.b, color.a);
}

bool GraphicsBackend::fillRect(const SDL_Rect& rect) {
    ++drawCalls_;
    return SDL_RenderFillRect(renderer_, &rect) == 0;
}

bool GraphicsBackend::drawLines(const SDL_Point* points, int count) {
    ++drawCalls_;
    return SDL_RenderDrawLines(renderer_, points, count) == 0;
}

void GraphicsBackend::present() {
    SDL_RenderPresent(renderer_);
    recordFrame();
}

void GraphicsBackend::recordFrame() {
    if (!frameStart_) return;
    const uint64_t now = SDL_GetPerformanceCounter();
    const double ms = 1000.0 * static_cast<double>(now - frameStart_) /
                      static_cast<double>(SDL_GetPerformanceFrequency());
    frameStart_ = 0;
    ++frameCount_;
    totalFrameMs_ += ms;
    if (ms > maxFrameMs_) maxFrameMs_ = ms;
    fpsWindowMs_ += ms;
    ++fpsWindowFrames_;
    if (fpsWindowMs_ >= 500.0) {
        fps_ = fpsWindowFrames_ * 1000.0 / fpsWindowMs_;
        fpsWindowMs_ = 0.0;
        fpsWindowFrames_ = 0;
    }
    lastFrame_ = now;
}

GraphicsMetrics GraphicsBackend::metrics() const {
    GraphicsMetrics result;
    result.fps = fps_;
    result.averageFrameMs = frameCount_ ? totalFrameMs_ / frameCount_ : 0.0;
    result.maximumFrameMs = maxFrameMs_;
    result.frames = frameCount_;
    result.drawCalls = drawCalls_;
    return result;
}

const SDL_RendererInfo& GraphicsBackend::rendererInfo() const { return info_; }

bool GraphicsBackend::runRenderingTests(GraphicsTestResult* results, size_t capacity, size_t& count) {
    count = 0;
    if (!renderer_ || !results || capacity < 4) return false;

    SDL_Rect logical{};
    int logicalW = 0, logicalH = 0;
    SDL_RenderGetLogicalSize(renderer_, &logicalW, &logicalH);
    logical.w = logicalW;
    logical.h = logicalH;

    results[count++] = {"renderer-info", info_.name != nullptr,
                        info_.name ? info_.name : "renderer name unavailable"};
    results[count++] = {"logical-size", logicalW > 0 && logicalH > 0,
                        logicalW > 0 && logicalH > 0 ? "logical dimensions configured" : "logical dimensions missing"};

    SDL_BlendMode blend = SDL_BLENDMODE_INVALID;
    const bool blendOk = SDL_GetRenderDrawBlendMode(renderer_, &blend) == 0;
    results[count++] = {"blend-mode-query", blendOk,
                        blendOk ? "draw blend mode query succeeded" : SDL_GetError()};

    const SDL_Color oldColor{0, 0, 0, 255};
    setDrawColor(SDL_Color{17, 31, 47, 255});
    const bool clearOk = SDL_RenderClear(renderer_) == 0;
    SDL_Rect testRect{8, 8, 24, 24};
    setDrawColor(SDL_Color{220, 80, 60, 255});
    const bool drawOk = fillRect(testRect);
    SDL_RenderPresent(renderer_);
    setDrawColor(oldColor);
    results[count++] = {"clear-and-fill", clearOk && drawOk,
                        clearOk && drawOk ? "clear and rectangle submission succeeded" : SDL_GetError()};
    bool allPassed = true;
    for (size_t i = 0; i < count; ++i) allPassed = allPassed && results[i].passed;
    return allPassed;
}

}
