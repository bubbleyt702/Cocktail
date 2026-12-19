# CocKtail

**A native PS4 application foundation for a future Android/Roblox compatibility runtime.**

CocKtail v0.1 established the native launcher. v0.2 added an initial PS4-native component loader and a JNI bridge boundary. v0.3 adds a graphics backend abstraction, rendering smoke tests, and frame-time instrumentation. Android applications and Roblox still cannot run.

## v0.1 — Native application foundation

- OpenOrbis native executable and PKG packaging
- SDL2 video initialization and rendering
- PS4 controller navigation through Orbis Pad
- USB keyboard navigation through SDL events
- Launcher interface and startup/shutdown diagnostics at `/data/Cocktail.log`

## v0.2 — Compatibility foundation

- Android native-library ABI and runtime compatibility research
- JNI bridge interface with explicit no-ART status
- PS4-native SPRX component manifest parsing, validation, loading, status reporting, and reverse-order unloading

Read the technical documents:
- [Android native-library compatibility](docs/ANDROID_NATIVE_COMPATIBILITY.md)
- [JNI compatibility architecture](docs/JNI_ARCHITECTURE.md)
- [Runtime component loading](docs/RUNTIME_COMPONENT_LOADING.md)

**Important:** The v0.2 loader handles PS4-native SPRX modules only. It does not load Android ARM `.so` files. The JNI bridge deliberately reports `NoRuntime` because ART is not implemented. There is no ARM translator, Bionic implementation, Android framework, graphics translation, or Roblox client support yet.

### PS4-native component loading

Place trusted PS4-compatible `.sprx` modules in `/data/Cocktail/components/` and list each filename on its own line in `/data/Cocktail/components/manifest.txt`. Lines beginning with `#` are comments. CocKtail validates filenames, rejects path separators, loads listed modules through the PS4 module loader, displays loaded/total counts, and attempts reverse-order unloading on exit. This is a PS4 module mechanism, not Android native-library compatibility.

## v0.3 — Graphics foundation

- SDL2-backed PS4 graphics backend interface for draw-color, rectangle, and line operations
- Startup renderer and command-submission smoke tests, with results logged to `/data/Cocktail.log`
- Frame metrics: rolling FPS, average frame time, maximum frame time, frame count, and draw-call count
- UI reporting for graphics test status and performance measurements

Read [Graphics backend and test scope](docs/GRAPHICS_BACKEND.md).

These tests verify renderer setup and command submission, not pixel-perfect output, GPU correctness, or Android graphics compatibility. Hardware testing is still required.

## Build

The GitHub Actions workflow builds with OpenOrbis Toolchain v0.5.4 and the SDL-PS4 port. Run it from the Actions tab.

## Controls

| Input | Action |
|---|---|
| D-pad Up / Down | Move selection |
| Cross | Select |
| Circle | Return to first item |
| Options | Exit |
| USB keyboard arrows / W,S | Move selection |
| Enter / Space | Select |
| Escape | Exit |

## Target

Developed for jailbroken PS4 systems using the OpenOrbis homebrew toolchain. Compatibility with individual firmware versions must be verified on hardware.

## License

MIT. See [LICENSE](LICENSE).
