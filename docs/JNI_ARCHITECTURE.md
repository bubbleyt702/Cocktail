# JNI Compatibility Architecture

## Status
Architecture proposal for CocKtail v0.2. There is no working JNI implementation in this milestone.

## Why JNI needs a runtime
JNI is not simply a collection of exported C functions. Native code normally receives a JNIEnv pointer associated with a running Java VM. That interface exposes VM operations for class lookup, method and field access, object references, strings, arrays, exceptions, and native method registration.

A compatible implementation therefore needs a managed-runtime contract, not just stub symbols.

## Proposed layers
Android application / native library
              |
       JNI-facing interface
              |
      JNI compatibility layer
              |
   Managed-runtime abstraction
              |
       Runtime services
              |
       CocKtail host layer

### JNI-facing interface
Defines the shape of JNI calls and validates arguments. It must eventually account for:
- JNIEnv and JavaVM lifecycle
- Local, global, and weak global references
- Class, method, and field identifiers
- Primitive and object types
- Strings and arrays
- Pending exceptions
- Native method registration and invocation

### Managed-runtime abstraction
Owns class metadata, object lifetime, method dispatch, and thread attachment. JNI cannot work without a managed runtime behind it.

### Runtime services
Provides explicitly implemented platform services. Android framework classes must not be reported as available merely because a JNI symbol exists.

## Design constraints
- Keep JNI types and implementation details behind a dedicated interface.
- Define error behaviour for unsupported classes and methods.
- Track reference ownership and thread attachment explicitly.
- Do not return fake successful results for unimplemented JNI calls.
- Keep Android API compatibility separate from JNI mechanics.

## v0.2 boundary
This milestone adds architecture and terminology only. It does not implement ART, Java bytecode execution, or working Android application support.
