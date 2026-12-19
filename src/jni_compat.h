#pragma once

#include <cstdint>
#include <cstddef>

namespace cocktail {
namespace jni {

enum class Status : int32_t {
    Ok = 0,
    NotImplemented = -1,
    InvalidArgument = -2,
    NoRuntime = -3,
    UnsupportedOperation = -4
};

enum class ValueType : uint8_t {
    Void, Boolean, Byte, Char, Short, Int, Long, Float, Double, Object
};

struct MethodDescriptor {
    const char* className;
    const char* methodName;
    const char* signature;
    bool isStatic;
};

struct RuntimeInfo {
    uint32_t interfaceVersion;
    bool managedRuntimeAttached;
    bool androidFrameworkAvailable;
};

class JniBridge {
public:
    static constexpr uint32_t INTERFACE_VERSION = 1;

    JniBridge();
    Status attachCurrentThread();
    Status detachCurrentThread();
    Status findClass(const char* className, void** classHandle);
    Status registerNativeMethods(void* classHandle, const MethodDescriptor* methods, size_t count);
    RuntimeInfo info() const;

private:
    bool attached_;
};

}
}
