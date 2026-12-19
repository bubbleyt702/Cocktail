# Cocktail

**A native PS4 application foundation for a future Roblox compatibility runtime.**

Cocktail v0.1 is the native application shell. It is not yet capable of running Roblox.

## v0.1 scope

- OpenOrbis native executable and PKG packaging
- SDL2 video initialization and rendering
- PS4 controller navigation through Orbis Pad
- USB keyboard navigation through SDL events
- Cocktail-branded launcher interface
- Startup and shutdown diagnostics at `/data/Cocktail.log`

## Build

The GitHub Actions workflow builds with OpenOrbis Toolchain v0.5.4 and the SDL-PS4 port. Run it from the Actions tab with **Build Cocktail v0.1**.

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

The Roblox Client menu item is intentionally a placeholder. Android runtime compatibility, JNI, graphics translation and Roblox client support are not included in v0.1.

## Target

Developed for jailbroken PS4 systems using the OpenOrbis homebrew toolchain. Compatibility with individual firmware versions must be verified on hardware.

## License

MIT. See [LICENSE](LICENSE).
