#pragma once

#include <tyra>
#include "scene.hpp"

namespace Lighthouse {

/** A model together with the data Tyra needs to draw it. */
struct Drawable {
  Model model;
  Tyra::M4x4 matrix;
  Tyra::StaPipInfoBag info;
  Tyra::StaPipColorBag color;
  Tyra::StaPipBag bag;

  /** Call after the model is built. Vertex count must not change later. */
  void prepare(bool clip);
};

class Game : public Tyra::Game {
 public:
  Game(Tyra::Engine* engine);

  void init();
  void loop();

 private:
  void readPad();

  Tyra::Engine* engine;
  Tyra::StaticPipeline stapip;
  Tyra::Vec4 cameraPosition, cameraLookAt;
  Drawable sky, stars, sea, island, tower, beam;
  float time, cameraAngle, cameraDistance;
};

}  // namespace Lighthouse
