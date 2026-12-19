# Runtime Component Loading

## Status
Design baseline for CocKtail v0.2. The current PS4 application does not yet load Android shared objects or third-party runtime modules.

## Goals
CocKtail should separate the launcher, compatibility services, and future translation components. A component must declare what it provides and requires before the runtime considers it usable.

## Proposed component descriptor
A future component descriptor should include:
- Stable component identifier and version
- Component kind (host-native, compatibility service, translator, or Android payload)
- Target architecture and ABI
- Required runtime API version
- Declared dependencies
- Exported capabilities
- Integrity metadata
- Explicit support status

The descriptor is metadata, not proof that a binary is safe or compatible.

## Loading stages
1. Discover — enumerate components from a controlled data directory.
2. Parse — validate descriptor syntax and required fields.
3. Check — compare architecture, ABI, runtime version, and dependencies.
4. Verify — validate file integrity and reject unexpected paths.
5. Resolve — build dependency order and detect missing dependencies or cycles.
6. Load — load only a component type for which a real, tested loader exists.
7. Register — expose declared capabilities to the runtime.
8. Unload — release resources in reverse dependency order where supported.

## Security and reliability rules
- Never load a component solely because its filename ends in .so.
- Reject path traversal and paths outside the configured component directory.
- Do not execute untrusted payloads during metadata inspection.
- Fail closed on unknown ABI, unsupported component kind, missing dependency, or invalid descriptor.
- Keep diagnostics explicit: discovered, rejected, unsupported, loaded, or failed.
- Do not equate successful host-native loading with Android compatibility.

## v0.2 boundary
The first implementation should establish metadata validation and a host-native component interface. Android ARM binaries remain unsupported until instruction-set, ELF, linker, Bionic, and JNI requirements are implemented and tested independently.
