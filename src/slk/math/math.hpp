#pragma once

#include <slk/core.hpp>
#include "fwd.hpp"

//
// Conventions ...
// - Column Major matrix layout: This is the standard for most Render API/RHI (OpenGL, Vulkan, Bgfx), math libraries (Havok, SONY vector math) and academic publications
// - Right to left composition (M2.M1.v): API and literature using column major layout for matrix are using this composition order
// - Column vector
// - Left Handedness: In terms of camera/projection it means +Z is along the view vector
// - Union type punning: vectors/matrices expose several views of the same scalars (e.g. m_x.. <-> m_values[]) through unions.
//   This is undefined behavior in standard C++ but explicitly supported by clang/GCC; constant evaluation enforces the standard
//   rule, hence the `if consteval` paths. Packed layouts are verified in math.cpp.
//

namespace slk {

// Parameter passing: by value up to 16 bytes (fits in registers), const& above
template<typename T>
using Vector2Param = Vector2<T>;
template<typename T>
using Vector3Param = Vector3<T>;
template<typename T>
using Vector4Param = Vector4<T>;
template<typename T>
using AABB2Param = AABB2<T>;

template<typename T>
using Matrix2Param = Matrix2<T>;
template<typename T>
using Matrix3Param = Matrix3<T> const&;
template<typename T>
using Matrix4Param = Matrix4<T> const&;

enum class EHandedness : u8
{
    LEFT,
    RIGHT,

    DEFAULT = LEFT
};

// Depth range of the NDC cube targeted by a projection matrix
enum class ENdcDepth : u8
{
    ZERO_TO_ONE,      // Direct3D, Vulkan, Metal
    MINUS_ONE_TO_ONE, // OpenGL (a.k.a. homogeneous depth)
};

enum class EProjection : u8
{
    PERSPECTIVE,
    ORTHO,
};

struct PerspectiveProjectionParams {
    f32 m_fovy;
    f32 m_aspect; // width/height ratio
};

struct OrthoProjectionParams {
    f32 m_left;
    f32 m_right;
    f32 m_top;
    f32 m_bottom;
    f32 m_offset;
};

} // namespace slk
