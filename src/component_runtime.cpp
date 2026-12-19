#include <time.h>
extern "C" int nanosleep(const struct timespec* requested, struct timespec* remaining);
#include "component_runtime.h"

#include <orbis/libkernel.h>
#include <cstdio>
#include <cstring>

namespace cocktail {

static const char* COMPONENT_DIRECTORY = "/data/Cocktail/components/";

ComponentRuntime::ComponentRuntime() = default;

bool ComponentRuntime::validFilename(const std::string& name) const {
    if (name.empty() || name.size() > 96) return false;
    if (name.find('/') != std::string::npos || name.find('\\') != std::string::npos) return false;
    if (name == "." || name == "..") return false;
    return name.size() > 5 && name.compare(name.size() - 5, 5, ".sprx") == 0;
}

bool ComponentRuntime::loadManifest(const char* manifestPath) {
    components_.clear();
    lastError_.clear();

    if (!manifestPath || std::strncmp(manifestPath, "/data/Cocktail/", 15) != 0) {
        lastError_ = "Manifest path must be inside /data/Cocktail/";
        return false;
    }

    FILE* manifest = std::fopen(manifestPath, "r");
    if (!manifest) {
        lastError_ = "Component manifest not found";
        return false;
    }

    char line[128];
    while (std::fgets(line, sizeof(line), manifest)) {
        size_t length = std::strlen(line);
        while (length && (line[length - 1] == '\n' || line[length - 1] == '\r' || line[length - 1] == ' ' || line[length - 1] == '\t')) {
            line[--length] = '\0';
        }
        size_t start = 0;
        while (line[start] == ' ' || line[start] == '\t') ++start;
        if (line[start] == '\0' || line[start] == '#') continue;

        std::string filename(line + start);
        if (!validFilename(filename)) {
            lastError_ = "Rejected invalid component filename: " + filename;
            std::fclose(manifest);
            return false;
        }

        bool duplicate = false;
        for (const auto& item : components_) {
            if (item.filename == filename) duplicate = true;
        }
        if (duplicate) continue;

        std::string fullPath = std::string(COMPONENT_DIRECTORY) + filename;
        FILE* candidate = std::fopen(fullPath.c_str(), "rb");
        if (!candidate) {
            components_.push_back({filename, -1, -1, false});
            lastError_ = "Component file missing: " + filename;
            continue;
        }
        std::fclose(candidate);

        int32_t moduleResult = static_cast<int32_t>(
            sceKernelLoadStartModule(fullPath.c_str(), 0, nullptr, 0, nullptr, nullptr));
        bool loaded = moduleResult >= 0;
        components_.push_back({filename, loaded ? moduleResult : -1, moduleResult, loaded});
        if (!loaded) lastError_ = "PS4 module loader rejected: " + filename;
    }

    std::fclose(manifest);
    return true;
}

void ComponentRuntime::unloadAll() {
    for (auto it = components_.rbegin(); it != components_.rend(); ++it) {
        if (!it->loaded) continue;
        int32_t stopResult = 0;
        int32_t result = sceKernelStopUnloadModule(
            static_cast<uint32_t>(it->handle), 0, nullptr, 0, nullptr, &stopResult);
        if (result >= 0) {
            it->loaded = false;
            it->handle = -1;
        } else {
            lastError_ = "Failed to unload component: " + it->filename;
        }
    }
}

size_t ComponentRuntime::componentCount() const { return components_.size(); }

size_t ComponentRuntime::loadedCount() const {
    size_t count = 0;
    for (const auto& item : components_) if (item.loaded) ++count;
    return count;
}

const std::vector<RuntimeComponent>& ComponentRuntime::components() const { return components_; }
const std::string& ComponentRuntime::lastError() const { return lastError_; }

}
