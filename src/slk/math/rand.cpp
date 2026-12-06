#include "rand.hpp"
#include "primitives.hpp"
#include "constants.hpp"

#include <slk/diagnostics.hpp>

import std;

namespace slk {

RandGen::RandGen()
    : m_engine(std::random_device{}()) { }

RandGen::RandGen(RandSeed seed)
    : m_engine(seed.m_val) 
{
}

void RandGen::reset(RandSeed seed) {
    m_engine.seed(seed.m_val);
}

Vector2f genRandPointInCircle(RandGen& rnd, Circle const& circle) {

    const slk::f32 pos_angle = rnd.gen(0.f, 2.f * slk::PI_F32);
    const slk::f32 pos_dist = std::sqrt(rnd.gen(0.f, 1.f)) * circle.m_radius;

    return circle.m_center + Vector2f{std::cos(pos_angle), std::sin(pos_angle)} * pos_dist;
}

Vector2f genRandPointInRing(RandGen& rnd, Circle const& circle, f32 inner_ring_radius) {
    sb_assert(inner_ring_radius < circle.m_radius);

    const slk::f32 pos_angle = rnd.gen(0.f, 2.f * slk::PI_F32);
    const slk::f32 pos_dist = std::sqrt(rnd.gen(0.f, 1.f)) * (circle.m_radius - inner_ring_radius) + inner_ring_radius;

    return circle.m_center + Vector2f{std::cos(pos_angle), std::sin(pos_angle)} * pos_dist;
}

}
