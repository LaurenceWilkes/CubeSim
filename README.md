# CubeSim

This is a C++17 simulation of a cube floating in space, the four walls are set up to detect impact and the cube will perfectly elastically rebound after impact.
Quaternions are used for rotation as they offer a simpler medium than matrices for storing the orientation without the "gimbal lock" that would be present in a vector representation.
The rendering is performed with raylib.

<p align="center">
  <img src="assets/simulation.gif" width="640" alt="A wireframe cube bouncing off the four walls of the simulation">
</p>

## Requirements

The desktop version requires CMake 3.24 or later, Git, a C compiler and a C++17 compiler.
CMake downloads raylib 6.0 automatically using `FetchContent`.

Building the web version requires Emscripten (tested with 7.0.5).

## Web version

This WebAssembly version of the simulation can be embedded in a website.
The compiled C++ code handles the cube's state, rotation maths, collision detection and response, and time integration.
JavaScript handles the animation loop and rendering.

### How to use

Run the following
```sh
em++ -std=c++17 -O3 -Isrc web/bridge.cpp src/cube.cpp src/wall.cpp src/collision.cpp --no-entry -sMODULARIZE -sEXPORTED_RUNTIME_METHODS=HEAPF64 -o web/cube.mjs
```

- Copy `web/cube.mjs`, `web/cube.wasm` and `web/animation.mjs` into the same directory as your HTML.
- Copy the canvas, toggle button, module script and associated CSS from `web/test.html`. The script expects both `#cube` and `#toggle`.

