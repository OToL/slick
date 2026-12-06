#pragma once

#include "vector3.hpp"
#include "vector2.hpp"

namespace slk {

struct Ray3f {
    Vector3f m_pos;
    Vector3f m_dir;
};

struct Plane {
    Vector3f m_normal;
    f32 m_dist;
};

struct Circle {
    Vector2f m_center;
    f32 m_radius;
};

} // namespace slk

