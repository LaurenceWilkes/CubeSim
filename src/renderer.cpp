#include "renderer.hpp"
#include "maths.hpp"
#include "cube.hpp"
extern "C" {
  #include "raylib.h"
}

namespace {

  constexpr float wireWidth = 2.0f;

  constexpr Color pink   = {255, 116, 166, 255};
  constexpr Color orange = {255, 135,  32, 255};
  constexpr Color green  = { 67, 215,  85, 255};
  constexpr Color yellow = {249, 255,   0, 255};
  constexpr Color blue   = { 54, 166, 255, 255};
  constexpr Color lilac  = {193, 154, 255, 255};

  Vector2 project(const Vect& p, int height, double scale) {
    return {
      static_cast<float>(p.x * scale),
      static_cast<float>(height - p.z * scale)
    };
  }

} // unnamed namespace

Renderer::Renderer(int width, int height, double scale)
    : width_(width), height_(height), scale_(scale) {
  SetConfigFlags(FLAG_MSAA_4X_HINT);
  InitWindow(width, height, "Cube");
  SetTargetFPS(60);
}

bool Renderer::shouldClose() const {
  return WindowShouldClose();
}

void Renderer::beginFrame() const {
  BeginDrawing();
  ClearBackground(BLACK);
}

void Renderer::endFrame() const {
  EndDrawing();
}

void Renderer::draw(const Cube& cube) const {
  // Corner names give the signs of local x, y, z (m = minus, p = plus).
  Corners c = cube.corners();
  Vector2 mmm = project(c[0], height_, scale_);
  Vector2 mmp = project(c[1], height_, scale_);
  Vector2 mpm = project(c[2], height_, scale_);
  Vector2 mpp = project(c[3], height_, scale_);
  Vector2 pmm = project(c[4], height_, scale_);
  Vector2 pmp = project(c[5], height_, scale_);
  Vector2 ppm = project(c[6], height_, scale_);
  Vector2 ppp = project(c[7], height_, scale_);

  DrawLineEx(mmm, mmp, wireWidth, pink); // left square
  DrawLineEx(mmp, mpp, wireWidth, yellow);
  DrawLineEx(mpp, mpm, wireWidth, pink);
  DrawLineEx(mpm, mmm, wireWidth, yellow);
  DrawLineEx(pmm, pmp, wireWidth, orange); // right square
  DrawLineEx(pmp, ppp, wireWidth, green);
  DrawLineEx(ppp, ppm, wireWidth, orange);
  DrawLineEx(ppm, pmm, wireWidth, green);
  DrawLineEx(mmm, pmm, wireWidth, blue); // connecting lines
  DrawLineEx(mmp, pmp, wireWidth, blue);
  DrawLineEx(mpm, ppm, wireWidth, lilac);
  DrawLineEx(mpp, ppp, wireWidth, lilac);
}

Renderer::~Renderer() {
  CloseWindow();
}

