#pragma once

#include <tyra>
#include <vector>

namespace Lighthouse {

/** A list of triangles with one color per vertex. */
struct Model {
  std::vector<Tyra::Vec4> vertices;
  std::vector<Tyra::Color> colors;

  void vertex(const Tyra::Vec4& v, const Tyra::Color& c);
  void tri(const Tyra::Vec4& a, const Tyra::Vec4& b, const Tyra::Vec4& c,
           const Tyra::Color& color);
};

void buildSky(Model& m);
void buildStars(Model& m);
void buildSea(Model& m);
void animateSea(Model& m, float time);
void buildIsland(Model& m);
void buildLighthouse(Model& m);
/** Beam points along +X from the origin, rotate and move it with a matrix. */
void buildBeam(Model& m);

}  // namespace Lighthouse
