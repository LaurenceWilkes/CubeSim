# CubeSim

This is a C++17 simulation of a cube floating in space, the four walls are set up to detect impact and the cube will perfectly elastically rebound after impact.
Quaternions are used for rotation as they offer a simpler medium than matrices for storing the orientation without the "gimbal lock" that would be present in a vector representation.
The rendering is performed with raylib.

<p align="center">
  <img src="assets/simulation.gif" width="640" alt="A wireframe cube bouncing off the four walls of the simulation">
</p>

## Requirements

CMake 3.24 or later, Git, a C compiler and a C++17 compiler. 
CMake downloads raylib 6.0 automatically.
