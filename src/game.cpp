#include <math.h>
#include "game.hpp"

using Tyra::Color;
using Tyra::M4x4;
using Tyra::Vec4;

namespace Lighthouse {

void Drawable::prepare(bool clip) {
  matrix = M4x4::Identity;
  info.model = &matrix;
  info.shadingType = Tyra::TyraShadingGouraud;
  if (clip) {
    info.frustumCulling = Tyra::PipelineInfoBagFrustumCulling_Precise;
    info.fullClipChecks = true;
  }
  color.many = model.colors.data();
  bag.info = &info;
  bag.color = &color;
  bag.vertices = model.vertices.data();
  bag.count = model.vertices.size();
}

Game::Game(Tyra::Engine* t_engine)
    : engine(t_engine), time(0.0F), cameraAngle(0.9F), cameraDistance(55.0F) {}

void Game::init() {
  stapip.setRenderer(&engine->renderer.core);
  engine->renderer.setClearScreenColor(Color(6.0F, 8.0F, 28.0F));

  buildSky(sky.model);
  buildStars(stars.model);
  buildSea(sea.model);
  buildIsland(island.model);
  buildLighthouse(tower.model);
  buildBeam(beam.model);

  animateSea(sea.model, 0.0F);

  sky.prepare(true);
  stars.prepare(false);
  sea.prepare(true);
  island.prepare(true);
  tower.prepare(true);
  beam.prepare(true);
}

void Game::readPad() {
  const auto& pressed = engine->pad.getPressed();
  const auto& stick = engine->pad.getLeftJoyPad();

  if (pressed.DpadLeft || stick.h < 64) cameraAngle -= 0.03F;
  if (pressed.DpadRight || stick.h > 192) cameraAngle += 0.03F;
  if (pressed.DpadUp || stick.v < 64) cameraDistance -= 0.6F;
  if (pressed.DpadDown || stick.v > 192) cameraDistance += 0.6F;

  if (cameraDistance < 30.0F) cameraDistance = 30.0F;
  if (cameraDistance > 90.0F) cameraDistance = 90.0F;
}

void Game::loop() {
  time += 1.0F / 60.0F;
  readPad();

  cameraPosition = Vec4(cosf(cameraAngle) * cameraDistance, 16.0F,
                        sinf(cameraAngle) * cameraDistance);
  cameraLookAt = Vec4(0.0F, 10.0F, 0.0F);

  animateSea(sea.model, time);

  // Turn around the lamp room
  M4x4 translation = M4x4::Identity;
  M4x4 rotation = M4x4::Identity;
  translation.translateY(18.8F);
  rotation.rotateY(time * 0.7F);
  beam.matrix = translation * rotation;

  engine->renderer.beginFrame(
      Tyra::CameraInfo3D(&cameraPosition, &cameraLookAt));
  {
    engine->renderer.renderer3D.usePipeline(stapip);
    stapip.core.render(&sky.bag);
    stapip.core.render(&stars.bag);
    stapip.core.render(&sea.bag);
    stapip.core.render(&island.bag);
    stapip.core.render(&tower.bag);
    // Transparent, so it goes last
    stapip.core.render(&beam.bag);
  }
  engine->renderer.endFrame();
}

}  // namespace Lighthouse
