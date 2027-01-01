#include <array>
#include <algorithm>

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

  struct Edge {
    Vect a;
    Vect b;
    Color color;
  };

  void drawEdge(const Edge& e, int height, double scale) {
    Vector2 a = project(e.a, height, scale);
    Vector2 b = project(e.b, height, scale);
    DrawLineEx(a, b, wireWidth, e.color);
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
  Corners c = cube.corners();
  std::array<Edge, 12> edges{{
    {c[0], c[1], pink}, // left square
    {c[1], c[3], yellow},
    {c[3], c[2], pink},
    {c[2], c[0], yellow},
    {c[4], c[5], orange}, // right square
    {c[5], c[7], green},
    {c[7], c[6], orange},
    {c[6], c[4], green},
    {c[0], c[4], blue}, // connecting lines
    {c[1], c[5], blue},
    {c[2], c[6], lilac},
    {c[3], c[7], lilac},
  }};

  auto comp = [](const Edge& lhs, const Edge& rhs) {
    return lhs.a.y + lhs.b.y > rhs.a.y + rhs.b.y;
  };
  std::sort(edges.begin(), edges.end(), comp);

  for (const Edge& edge : edges) {
    drawEdge(edge, height_, scale_);
  }
}

Renderer::~Renderer() {
  CloseWindow();
}

