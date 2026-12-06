#pragma once

#include <slk/base.hpp>
#include <slk/features.hpp>

#include "vector3.hpp"
#include "fwd.hpp"

import std;

namespace slk {

struct RayHit {
    Vector3f m_point;
    f32 m_t;
};

// returns false when the ray is parallel to the plane or points away from it; out_hit is left untouched
sb_inline b8 intersect(Ray3f const& ray, Plane const& plane, RayHit& out_hit);

} // namespace slk

#include sb_inline_hpp("intersection.inl")
