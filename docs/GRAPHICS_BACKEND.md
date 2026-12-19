# Graphics backend — v0.3

## Scope

v0.3 introduces a small rendering abstraction over the existing SDL2 PS4 renderer. It is a PS4 rendering backend foundation, not an Android graphics translator.

## Implemented

- Renderer initialization and renderer capability/name query.
- Backend calls for draw-color selection, rectangle fills, and line strips.
- Startup smoke tests for renderer information, logical-size configuration, blend-mode query, and clear/fill command submission.
- Startup test results written to `/data/Cocktail.log`.
- Frame timing instrumentation: average frame time, maximum observed frame time, frame count, and a rolling FPS estimate.
- UI status display for graphics smoke tests and performance metrics.

## Test limitations

The current tests validate SDL2 renderer setup and command submission. They do not prove pixel-perfect output, GPU correctness, shader compatibility, or Android OpenGL ES/Vulkan compatibility. Hardware validation is still required on the target PS4.

## Performance investigation

Metrics are collected around each application frame. The displayed FPS is a rolling estimate updated over a 500 ms window. Average and maximum frame times are measured in milliseconds. These are diagnostic measurements, not a benchmark guarantee. The current backend does not yet profile GPU execution separately from CPU submission or presentation blocking.

## Future work

- Pixel readback tests where supported by the PS4 SDL2 port.
- GPU/CPU timing separation.
- Texture upload, sampling, and lifetime tests.
- Android graphics API translation design and implementation.
