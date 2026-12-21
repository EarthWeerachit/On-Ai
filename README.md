# OR AI Creator - Graphic Design Agent V1.0.0

This repository contains the C++20 core for
`OR-AI-ARTISTS-GD-CDCI-001`. It validates briefs and asset rights, builds a
versioned mock prompt manifest, and invokes only a deterministic mock renderer.

The implementation does not call an external model, export production image
formats, publish assets, or calculate a production artifact digest.

## Build

Requirements:

- CMake 3.25+
- A C++20 compiler
- Ninja
- GoogleTest 1.14+

```bash
cmake --preset release
cmake --build --preset release --parallel
ctest --preset release
```

For a debug build with assertions and debug symbols:

```bash
cmake --preset debug
cmake --build --preset debug --parallel
ctest --preset debug
```
