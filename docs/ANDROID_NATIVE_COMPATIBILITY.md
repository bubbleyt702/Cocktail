# Android Native-Library Compatibility Research

## Status
Research baseline for CocKtail v0.2. This is an engineering assessment, not a claim that Android libraries can currently execute on PS4.

## The compatibility gap
An Android native library is normally an ELF shared object, but matching the file format is not sufficient. A library also depends on its CPU instruction set, calling convention, dynamic linker, C/C++ runtime, system libraries, Android API level, and process/runtime services.

CocKtail targets the PS4's x86-64 FreeBSD-derived Orbis environment through OpenOrbis. Android applications commonly ship ARMv7 (armeabi-v7a) and/or AArch64 (arm64-v8a) native libraries and expect Android's Bionic libc and linker environment. These differences prevent directly loading a typical Android shared object into the current CocKtail process.

## Compatibility dimensions

| Dimension | Android native environment | CocKtail target | Required work |
|---|---|---|---|
| CPU ABI | ARMv7 / AArch64 | x86-64 | Instruction translation or compatible x86-64 build |
| ELF ABI | Android ELF conventions | Orbis/FreeBSD-derived ELF | Loader and relocation compatibility |
| C library | Bionic | Orbis libc environment | Bionic API compatibility layer |
| Dynamic linker | Android linker | Orbis loader facilities | Dependency and symbol resolution |
| JNI | Usually provided by ART | No Android VM | JNI interface and managed runtime |
| Android APIs | Framework and NDK APIs | No Android framework | Explicit API service implementations |
| Graphics | Android graphics stack | PS4 graphics interfaces | Separate graphics translation project |

## Practical conclusions
1. Do not pass an Android shared object directly to a host loader and assume it is compatible.
2. Inspect each candidate library's ELF machine, ELF class, dependencies, symbol versions, and Android API requirements before attempting execution.
3. Distinguish libraries that can be rebuilt for x86-64 from binaries that require instruction translation.
4. Keep Android ABI libraries separate from CocKtail-native runtime components.
5. Treat Bionic, JNI, Android framework, and graphics compatibility as independent workstreams.

## v0.2 deliverables
- Document the ABI and runtime gaps.
- Define a library inspection record for future compatibility tests.
- Establish a component boundary so future compatibility implementations remain separate from the SDL2 launcher.

## Not included
No ARM emulator, binary translator, Bionic replacement, Android framework, ART virtual machine, or Roblox client support is implemented by this research document.
