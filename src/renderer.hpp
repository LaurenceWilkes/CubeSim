#pragma once

#include "cube.hpp"

class Renderer {
public:
  Renderer(int width, int height, double scale);
  bool shouldClose() const;
  void beginFrame() const;
  void endFrame() const;
  void draw(const Cube& cube) const;
  ~Renderer();
private:
  const int width_;
  const int height_;
  const double scale_;
};
