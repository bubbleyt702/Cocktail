# 🧋 CocKtail

### A native PS4 compatibility-runtime foundation

CocKtail is an experimental **OpenOrbis + SDL2 homebrew project** exploring the foundations needed for a future Android application compatibility runtime on PS4.

> ⚠️ **Current status:** CocKtail is a native PS4 application foundation. It does **not** run Android apps or Roblox yet.

---

## 🚀 Project progress

| Version | Milestone | Status |
|---|---|---|
| **v0.1** | Native PS4 application foundation | ✅ Build completed |
| **v0.2** | Compatibility foundation and PS4 module loader | ✅ Build completed |
| **v0.3** | Graphics backend, rendering tests and performance metrics | ✅ Build completed; hardware validation required |

## 🧩 v0.1 — Native application foundation

- 🛠️ OpenOrbis native executable and PKG packaging
- 🖥️ SDL2 video initialization and rendering
- 🎮 PS4 controller navigation through Orbis Pad
- ⌨️ USB keyboard navigation through SDL events
- 📝 Startup and shutdown diagnostics written to `/data/Cocktail.log`

## 🔌 v0.2 — Compatibility foundation

- 🧪 Android native-library ABI and runtime compatibility research
- 🌉 JNI bridge interface with an explicit no-ART status
- 📦 PS4-native SPRX component manifest parsing and validation
- 🔄 Module loading, status reporting and reverse-order unloading

### PS4-native component loading

Place trusted PS4-compatible `.sprx` modules in:

`/data/Cocktail/components/`

List each module filename on its own line in:

`/data/Cocktail/components/manifest.txt`

Lines beginning with `#` are treated as comments. CocKtail validates filenames, loads listed modules through the PS4 module loader, displays loaded/total counts, and attempts reverse-order unloading on exit.

**Important limitations:** This loader handles PS4-native SPRX modules only. It does not load Android ARM `.so` files. The JNI bridge reports `NoRuntime` because Android Runtime (ART) is not implemented. There is currently no ARM translator, Bionic implementation, Android framework, or Roblox client support.

### 📚 v0.2 technical documentation

- [Android native-library compatibility](docs/ANDROID_NATIVE_COMPATIBILITY.md)
- [JNI compatibility architecture](docs/JNI_ARCHITECTURE.md)
- [Runtime component loading](docs/RUNTIME_COMPONENT_LOADING.md)

## 🎨 v0.3 — Graphics foundation

- 🖌️ SDL2-backed graphics backend for draw-color, rectangle and line operations
- 🧪 Startup renderer and command-submission smoke tests
- 📊 Rolling FPS estimate and average/maximum frame-time metrics
- 🔢 Frame count and draw-call count
- 📝 Graphics test results logged to `/data/Cocktail.log`
- 🖥️ UI reporting for graphics test status and performance measurements

See [Graphics backend and test scope](docs/GRAPHICS_BACKEND.md).

The tests check renderer setup and command submission. They do **not** establish pixel-perfect rendering, GPU correctness, or Android graphics compatibility. Real PS4 hardware testing is required.

## 🏗️ Build

CocKtail is built using **GitHub Actions**, **OpenOrbis Toolchain v0.5.4**, and the **SDL-PS4** port.

1. Open the repository's **Actions** tab.
2. Select the CocKtail build workflow.
3. Open a successful run and download its generated artifact.
4. Install and test the resulting PKG on a compatible jailbroken PS4.

A successful CI build confirms that the package was built; it does not guarantee runtime compatibility on every console or firmware.

## 🎮 Controls

| Input | Action |
|---|---|
| D-pad Up / Down | Move selection |
| Cross | Select |
| Circle | Return to first item |
| Options | Exit |
| USB keyboard arrows / W, S | Move selection |
| Enter / Space | Select |
| Escape | Exit |

## 🎯 Target platform

- **Platform:** PlayStation 4
- **Development toolchain:** OpenOrbis
- **Rendering/input layer:** SDL2
- **Target environment:** Jailbroken PS4 systems

Compatibility with individual PS4 firmware versions must be verified on hardware.

## 🗺️ Roadmap

The project is being developed incrementally. Future Android compatibility work will require substantial additional components, including runtime support, Android native-library compatibility, and graphics/API translation. These capabilities are not present in the current releases.

## 📄 License

MIT — see [LICENSE](LICENSE).
