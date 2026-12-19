# 🧋 CocKtail

<p align="center">
  <strong>Building the foundations of Android compatibility on PlayStation 4.</strong>
  <br />
  An experimental native PS4 homebrew project powered by OpenOrbis and SDL2.
</p>

<p align="center">
  <img src="https://img.shields.io/badge/platform-PlayStation%204-blue?logo=playstation" alt="Platform: PlayStation 4" />
  <img src="https://img.shields.io/badge/toolchain-OpenOrbis-informational" alt="OpenOrbis toolchain" />
  <img src="https://img.shields.io/badge/graphics-SDL2-orange" alt="SDL2 graphics" />
  <img src="https://img.shields.io/badge/license-GPL--3.0-blue" alt="GNU GPL version 3.0 license" />
</p>

CocKtail is an experimental project exploring the technical foundations that could eventually support Android applications on a jailbroken PS4. The project is being developed in stages, starting with a native PS4 application, then adding compatibility infrastructure and graphics work.

> ⚠️ **Reality check:** CocKtail does not currently run Android applications or Roblox. Android Runtime (ART), Bionic, Android framework support, ARM translation and Android graphics translation are not implemented.

---

## 📌 Development status

| Version | Milestone | Status |
|:--|:--|:--|
| **v0.1** | Native PS4 application foundation | ✅ Build completed |
| **v0.2** | Compatibility foundation and SPRX component loader | ✅ Build completed |
| **v0.3** | Graphics backend, rendering tests and performance investigation | 🧪 Build passed on development branch; PS4 testing pending |

The v0.3 work is currently on [PR #2](https://github.com/bubbleyt702/Cocktail/pull/2). It has not been merged into `main`.

---

## 🧱 v0.1 — Native application foundation

The first milestone established the native PS4 application and its basic input and rendering layer.

- 🛠️ Native executable and PKG packaging with OpenOrbis
- 🖼️ SDL2 video initialization and rendering
- 🎮 PS4 controller navigation through Orbis Pad
- ⌨️ USB keyboard navigation through SDL events
- 📝 Startup and shutdown diagnostics written to `/data/Cocktail.log`

## 🔌 v0.2 — Compatibility foundation

The second milestone introduced an initial native component system and a JNI boundary for future compatibility work.

- 🔍 Android native-library ABI and runtime compatibility research
- 🌉 JNI bridge interface with explicit `NoRuntime` status
- 📦 PS4-native SPRX component manifest parsing and validation
- ▶️ Module loading and status reporting
- 🔄 Reverse-order module unloading during shutdown

### 📂 Loading PS4-native components

CocKtail reads its component manifest from:

`/data/Cocktail/components/manifest.txt`

Place trusted PS4-compatible `.sprx` modules in:

`/data/Cocktail/components/`

Add each module filename to the manifest on a separate line. Lines beginning with `#` are treated as comments.

The loader validates filenames, rejects path separators, loads listed modules through the PS4 module loader, reports loaded and total module counts, and attempts to unload modules in reverse order when the application exits.

**This is not an Android library loader.** It loads PS4-native SPRX modules only; it cannot load Android ARM `.so` libraries.

### 📚 Compatibility documentation

- [Android native-library compatibility](docs/ANDROID_NATIVE_COMPATIBILITY.md)
- [JNI compatibility architecture](docs/JNI_ARCHITECTURE.md)
- [Runtime component loading](docs/RUNTIME_COMPONENT_LOADING.md)

## 🎨 v0.3 — Graphics foundation

The v0.3 development branch introduces an SDL2-backed graphics abstraction and basic rendering diagnostics.

- 🖌️ Graphics backend for draw-color, rectangle and line operations
- 🧪 Startup renderer and command-submission smoke tests
- 📊 Rolling FPS estimate
- ⏱️ Average and maximum frame-time measurements
- 🔢 Frame and draw-call counters
- 📝 Graphics test results written to `/data/Cocktail.log`

See the [Graphics backend and test scope](docs/GRAPHICS_BACKEND.md) document on the v0.3 branch.

These smoke tests check renderer setup and command submission. They do not prove pixel-perfect rendering, GPU correctness, or Android graphics compatibility. The v0.3 build has passed in GitHub Actions; testing on a physical PS4 is still required.

---

## 🏗️ Building

CocKtail uses GitHub Actions to build with:

- **OpenOrbis Toolchain:** v0.5.4
- **Graphics and input layer:** SDL-PS4 / SDL2
- **Build environment:** GitHub Actions

To run a build:

1. Open the repository's **Actions** tab.
2. Select the CocKtail build workflow.
3. Open the workflow run you want.
4. Download the generated artifact from the run's Artifacts section.

A successful GitHub Actions build confirms that the build completed. It does not guarantee that the resulting PKG works on every PS4 model or firmware.

## 🎮 Controls

| Input | Action |
|:--|:--|
| D-pad Up / Down | Move selection |
| Cross | Select |
| Circle | Return to first item |
| Options | Exit |
| USB keyboard arrows / W, S | Move selection |
| Enter / Space | Select |
| Escape | Exit |

## 🎯 Target platform

- **Device:** PlayStation 4
- **Environment:** Jailbroken PS4 systems
- **Native toolchain:** OpenOrbis
- **Rendering and input:** SDL2

Firmware and hardware compatibility must be verified through real-console testing. A successful build alone is not proof of runtime compatibility.

## 🛣️ Long-term direction

CocKtail is being developed incrementally. A future Android compatibility runtime would require major additional work, potentially including:

- Android Runtime (ART) support
- Bionic compatibility
- Android framework services
- ARM application compatibility or translation
- Android graphics and system API translation

These are future research and development areas, not features available in the current build. Roblox support is not implemented.

## 🤝 Contributing

Bug reports, build feedback and technically useful contributions are welcome. When reporting a problem, include the PS4 model, firmware version, CocKtail build/version, steps to reproduce, and relevant log output when available.

## 📄 License

CocKtail is licensed under the **GNU General Public License v3.0 (GPL-3.0)**. See [LICENSE](LICENSE) for the full license text.
