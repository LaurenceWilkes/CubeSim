#include "renderer.hpp"
#include "maths.hpp"
#include "cube.hpp"
extern "C" {
  #include "raylib.h"
}

namespace {

  Vector2 project(const Vect& p, int height, double scale) {
    return {
      static_cast<float>(p.x * scale),
      static_cast<float>(height - p.z * scale)
    };
  }

} // unnamed namespace

Renderer::Renderer(int width, int height, double scale)
    : width_(width), height_(height), scale_(scale) {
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
  Corners c = cube.corners();
  Vector2 mmm = project(c[0], height_, scale_);
  Vector2 mmp = project(c[1], height_, scale_);
  Vector2 mpm = project(c[2], height_, scale_);
  Vector2 mpp = project(c[3], height_, scale_);
  Vector2 pmm = project(c[4], height_, scale_);
  Vector2 pmp = project(c[5], height_, scale_);
  Vector2 ppm = project(c[6], height_, scale_);
  Vector2 ppp = project(c[7], height_, scale_);
  DrawLineV(mmm, mmp, WHITE); // left square
  DrawLineV(mmp, mpp, WHITE);
  DrawLineV(mpp, mpm, WHITE);
  DrawLineV(mpm, mmm, WHITE);
  DrawLineV(pmm, pmp, WHITE); // right square
  DrawLineV(pmp, ppp, WHITE);
  DrawLineV(ppp, ppm, WHITE);
  DrawLineV(ppm, pmm, WHITE);
  DrawLineV(mmm, pmm, WHITE); // connecting lines
  DrawLineV(mmp, pmp, WHITE);
  DrawLineV(mpm, ppm, WHITE);
  DrawLineV(mpp, ppp, WHITE);
}

Renderer::~Renderer() {
  CloseWindow();
}

