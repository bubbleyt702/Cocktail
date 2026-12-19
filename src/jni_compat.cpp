#include "jni_compat.h"

namespace cocktail {
namespace jni {

JniBridge::JniBridge() : attached_(false) {}

Status JniBridge::attachCurrentThread() {
    // A real JNI environment requires a managed VM (normally ART).
    // CocKtail v0.2 has no ART implementation, so attachment must fail explicitly.
    return Status::NoRuntime;
}

Status JniBridge::detachCurrentThread() {
    if (!attached_) return Status::NoRuntime;
    attached_ = false;
    return Status::Ok;
}

Status JniBridge::findClass(const char* className, void** classHandle) {
    if (!className || !classHandle) return Status::InvalidArgument;
    *classHandle = nullptr;
    return Status::NoRuntime;
}

Status JniBridge::registerNativeMethods(void* classHandle, const MethodDescriptor* methods, size_t count) {
    if (!classHandle || (!methods && count != 0)) return Status::InvalidArgument;
    return Status::NoRuntime;
}

RuntimeInfo JniBridge::info() const {
    return {INTERFACE_VERSION, attached_, false};
}

}
}
