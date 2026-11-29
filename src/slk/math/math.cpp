#include "math.hpp"
#include "vector2.hpp"
#include "vector3.hpp"
#include "vector4.hpp"
#include "matrix2.hpp"
#include "matrix3.hpp"
#include "matrix4.hpp"

#include <cstddef>

import std;

//
// Memory layout checks for the math types relying on union type punning (see math.hpp conventions):
// every view of a union (named members, arrays, columns) must alias the same packed scalars.
//

namespace slk {

namespace {

template <typename T>
struct LayoutChecks {
    // vectors: m_x.. <-> m_values[]
    static_assert(std::is_standard_layout_v<Vector2<T>>);
    static_assert(sizeof(Vector2<T>) == 2 * sizeof(T));
    static_assert(offsetof(Vector2<T>, m_y) == 1 * sizeof(T));

    static_assert(std::is_standard_layout_v<Vector3<T>>);
    static_assert(sizeof(Vector3<T>) == 3 * sizeof(T));
    static_assert(offsetof(Vector3<T>, m_z) == 2 * sizeof(T));

    static_assert(std::is_standard_layout_v<Vector4<T>>);
    static_assert(sizeof(Vector4<T>) == 4 * sizeof(T));
    static_assert(offsetof(Vector4<T>, m_w) == 3 * sizeof(T));

    // matrices: m_columnN <-> m_columns[] <-> m_values[] <-> m_RC, column major
    static_assert(std::is_standard_layout_v<Matrix2<T>>);
    static_assert(sizeof(Matrix2<T>) == 4 * sizeof(T));
    static_assert(offsetof(Matrix2<T>, m_column1) == 2 * sizeof(T));
    static_assert(offsetof(Matrix2<T>, m_01) == 2 * sizeof(T));

    static_assert(std::is_standard_layout_v<Matrix3<T>>);
    static_assert(sizeof(Matrix3<T>) == 9 * sizeof(T));
    static_assert(offsetof(Matrix3<T>, m_column1) == 3 * sizeof(T));
    static_assert(offsetof(Matrix3<T>, m_column2) == 6 * sizeof(T));
    static_assert(offsetof(Matrix3<T>, m_01) == 3 * sizeof(T));

    static_assert(std::is_standard_layout_v<Matrix4<T>>);
    static_assert(sizeof(Matrix4<T>) == 16 * sizeof(T));
    static_assert(offsetof(Matrix4<T>, m_column1) == 4 * sizeof(T));
    static_assert(offsetof(Matrix4<T>, m_column3) == 12 * sizeof(T));
    static_assert(offsetof(Matrix4<T>, m_01) == 4 * sizeof(T));
};

template struct LayoutChecks<f32>;
template struct LayoutChecks<i32>;

} // namespace

} // namespace slk
