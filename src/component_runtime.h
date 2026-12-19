#pragma once

#include <cstddef>
#include <cstdint>
#include <string>
#include <vector>

namespace cocktail {

struct RuntimeComponent {
    std::string filename;
    int32_t handle;
    int32_t loadResult;
    bool loaded;
};

class ComponentRuntime {
public:
    ComponentRuntime();
    bool loadManifest(const char* manifestPath);
    void unloadAll();
    size_t componentCount() const;
    size_t loadedCount() const;
    const std::vector<RuntimeComponent>& components() const;
    const std::string& lastError() const;

private:
    bool validFilename(const std::string& name) const;
    std::vector<RuntimeComponent> components_;
    std::string lastError_;
};

}
