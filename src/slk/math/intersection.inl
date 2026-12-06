#pragma once

#include "intersection.hpp"
#include <slk/base.hpp>
#include "primitives.hpp"
#include "utils.hpp"

namespace slk {

sb_inline b8 intersect(Ray3f const& ray, Plane const& plane, RayHit& out_hit) {

    f32 const dot_norm = ray.m_dir.dot(plane.m_normal);
    if (nearZero(dot_norm))
        return false;

    f32 const t = -(ray.m_pos.dot(plane.m_normal) + plane.m_dist)/dot_norm;
    if (t < 0.f)
        return false;

    out_hit = {.m_point = ray.m_pos + ray.m_dir*t, .m_t = t};
    return true;
}

} // namespace slk
