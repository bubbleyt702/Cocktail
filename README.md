# CocKtail

**A native PS4 application foundation for a future Android/Roblox compatibility runtime.**

CocKtail v0.1 established the native launcher. v0.2 establishes the compatibility research and architecture baseline. Neither milestone runs Android applications or Roblox.

## v0.1 — Native application foundation

- OpenOrbis native executable and PKG packaging
- SDL2 video initialization and rendering
- PS4 controller navigation through Orbis Pad
- USB keyboard navigation through SDL events
- Launcher interface and startup/shutdown diagnostics at `/data/Cocktail.log`

## v0.2 — Compatibility foundation

- Android native-library ABI and runtime compatibility research
- JNI compatibility architecture
- Runtime component-loading design and validation requirements

Read the technical documents:
- [Android native-library compatibility](docs/ANDROID_NATIVE_COMPATIBILITY.md)
- [JNI compatibility architecture](docs/JNI_ARCHITECTURE.md)
- [Runtime component loading](docs/RUNTIME_COMPONENT_LOADING.md)

**Important:** v0.2 documents the compatibility boundaries and architecture. It does not yet provide an Android ARM translator, Bionic implementation, ART virtual machine, Android framework, Android shared-library loader, graphics translation, or Roblox client support. Runtime component loading must only be considered implemented after a tested loader exists.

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
