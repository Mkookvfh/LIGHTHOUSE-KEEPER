#include <math.h>
#include "scene.hpp"
#include "sea_data.hpp"

using Tyra::Color;
using Tyra::Vec4;

namespace Lighthouse {

static const float TAU = 6.2831853F;

void Model::vertex(const Vec4& v, const Color& c) {
  vertices.push_back(v);
  colors.push_back(c);
}

void Model::tri(const Vec4& a, const Vec4& b, const Vec4& c,
                const Color& color) {
  vertex(a, color);
  vertex(b, color);
  vertex(c, color);
}

static Vec4 ring(float radius, float y, int i, int sides) {
  const float a = TAU * static_cast<float>(i % sides) / sides;
  return Vec4(cosf(a) * radius, y, sinf(a) * radius);
}

/** Band between two rings. Shading is baked per side, no runtime lights. */
static void frustumBand(Model& m, float r0, float y0, float r1, float y1,
                        int sides, const Color& base) {
  for (int i = 0; i < sides; i++) {
    const float a = TAU * (i + 0.5F) / sides;
    const float light = 0.65F + 0.35F * cosf(a - 0.8F);
    const Color c(base.r * light, base.g * light, base.b * light);
    m.tri(ring(r0, y0, i, sides), ring(r0, y0, i + 1, sides),
          ring(r1, y1, i, sides), c);
    m.tri(ring(r0, y0, i + 1, sides), ring(r1, y1, i + 1, sides),
          ring(r1, y1, i, sides), c);
  }
}

void buildSky(Model& m) {
  const int sides = 24;
  const float radius[] = {200.0F, 195.0F, 170.0F, 110.0F, 1.0F};
  const float height[] = {-10.0F, 15.0F, 70.0F, 140.0F, 180.0F};
  const Color color[] = {
      Color(96.0F, 70.0F, 110.0F), Color(60.0F, 48.0F, 96.0F),
      Color(30.0F, 30.0F, 72.0F), Color(12.0F, 14.0F, 44.0F),
      Color(6.0F, 8.0F, 28.0F)};

  for (int band = 0; band < 4; band++) {
    for (int i = 0; i < sides; i++) {
      const Vec4 a = ring(radius[band], height[band], i, sides);
      const Vec4 b = ring(radius[band], height[band], i + 1, sides);
      const Vec4 c = ring(radius[band + 1], height[band + 1], i, sides);
      const Vec4 d = ring(radius[band + 1], height[band + 1], i + 1, sides);
      m.vertex(a, color[band]);
      m.vertex(b, color[band]);
      m.vertex(c, color[band + 1]);
      m.vertex(b, color[band]);
      m.vertex(d, color[band + 1]);
      m.vertex(c, color[band + 1]);
    }
  }
}

void buildStars(Model& m) {
  for (int i = 0; i < 120; i++) {
    const float a = TAU * ((i * 197) % 360) / 360.0F;
    const float y = 25.0F + ((i * 89) % 90);
    const float r = 150.0F;
    const float s = 0.35F + (i % 3) * 0.15F;
    const float b = 160.0F + (i % 5) * 20.0F;
    const Vec4 p(cosf(a) * r, y, sinf(a) * r);
    m.tri(Vec4(p.x, p.y + s, p.z), Vec4(p.x - sinf(a) * s, p.y - s,
                                        p.z + cosf(a) * s),
          Vec4(p.x + sinf(a) * s, p.y - s, p.z - cosf(a) * s), Color(b, b, b));
  }
}

static const int SEA_CELLS = 32;
static const float SEA_HALF = 120.0F;

// How tall the biggest wave is. The island starts at -1.5.
static const float WAVE_HEIGHT = 1.2F;
// Cells of the height map per second
static const float WAVE_SPEED_X = 1.3F;
static const float WAVE_SPEED_Z = 0.8F;

/** Height map value at (u, v) in cells, wraps around and blends neighbours. */
static float sampleSea(float u, float v) {
  const int iu = static_cast<int>(floorf(u));
  const int iv = static_cast<int>(floorf(v));
  const float fu = u - iu, fv = v - iv;
  const int mask = SEA_DATA_SIZE - 1;
  const int u0 = iu & mask, u1 = (iu + 1) & mask;
  const int v0 = iv & mask, v1 = (iv + 1) & mask;
  const float a = SEA_HEIGHTS[v0][u0] * (1.0F - fu) + SEA_HEIGHTS[v0][u1] * fu;
  const float b = SEA_HEIGHTS[v1][u0] * (1.0F - fu) + SEA_HEIGHTS[v1][u1] * fu;
  return a * (1.0F - fv) + b * fv;
}

void buildSea(Model& m) {
  const float step = SEA_HALF * 2.0F / SEA_CELLS;
  for (int ix = 0; ix < SEA_CELLS; ix++) {
    for (int iz = 0; iz < SEA_CELLS; iz++) {
      const float x = -SEA_HALF + ix * step;
      const float z = -SEA_HALF + iz * step;
      const Vec4 a(x, 0.0F, z), b(x + step, 0.0F, z);
      const Vec4 c(x, 0.0F, z + step), d(x + step, 0.0F, z + step);
      // Real colors are set by animateSea()
      const Color color(12.0F, 30.0F, 62.0F);
      m.tri(a, b, c, color);
      m.tri(b, d, c, color);
    }
  }
}

void animateSea(Model& m, float time) {
  const float cells = SEA_DATA_SIZE / (SEA_HALF * 2.0F);
  for (size_t i = 0; i < m.vertices.size(); i++) {
    Vec4& v = m.vertices[i];
    const float h = sampleSea((v.x + SEA_HALF) * cells + time * WAVE_SPEED_X,
                              (v.z + SEA_HALF) * cells + time * WAVE_SPEED_Z);
    v.y = h * WAVE_HEIGHT;
    // No lights in this scene, so crests are brighter to show the shape
    const float k = 1.0F + h * 0.6F;
    m.colors[i] = Color(12.0F * k, 30.0F * k, 62.0F * k);
  }
}

void buildIsland(Model& m) {
  const Color sand(70.0F, 66.0F, 60.0F);
  const Color rock(52.0F, 58.0F, 70.0F);
  frustumBand(m, 18.0F, -1.5F, 14.0F, 1.2F, 12, sand);
  frustumBand(m, 14.0F, 1.2F, 8.0F, 3.0F, 12, rock);
  frustumBand(m, 8.0F, 3.0F, 0.1F, 3.4F, 12, rock);
}

void buildLighthouse(Model& m) {
  const Color white(190.0F, 190.0F, 200.0F);
  const Color red(150.0F, 45.0F, 50.0F);
  const Color iron(40.0F, 40.0F, 52.0F);
  frustumBand(m, 3.0F, 3.0F, 2.6F, 8.0F, 10, white);
  frustumBand(m, 2.6F, 8.0F, 2.3F, 11.0F, 10, red);
  frustumBand(m, 2.3F, 11.0F, 1.9F, 17.0F, 10, white);
  frustumBand(m, 2.6F, 17.0F, 2.6F, 17.6F, 10, iron);
  frustumBand(m, 2.6F, 17.6F, 0.1F, 17.6F, 10, iron);
  frustumBand(m, 1.5F, 17.6F, 1.5F, 20.0F, 10, Color(255.0F, 224.0F, 140.0F));
  frustumBand(m, 2.0F, 20.0F, 0.1F, 22.0F, 10, red);
}

void buildBeam(Model& m) {
  const Color bright(255.0F, 230.0F, 160.0F, 56.0F);
  const Color fade(255.0F, 230.0F, 160.0F, 0.0F);
  const int sides = 8;
  const float length = 70.0F, radius = 6.0F;
  for (int i = 0; i < sides; i++) {
    const float a = TAU * i / sides;
    const float b = TAU * (i + 1) / sides;
    m.vertex(Vec4(1.5F, 0.0F, 0.0F), bright);
    m.vertex(Vec4(length, sinf(a) * radius, cosf(a) * radius), fade);
    m.vertex(Vec4(length, sinf(b) * radius, cosf(b) * radius), fade);
  }
}

}  // namespace Lighthouse
