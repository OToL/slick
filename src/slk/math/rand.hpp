#pragma once

#include <slk/base.hpp>
#include <slk/diagnostics.hpp>
#include "vector2.hpp"

import std;

namespace slk {

struct Circle;

struct RandSeed {
    explicit RandSeed(u32 val) : m_val(val) {}
    u32 m_val;
};

struct RandGen {
    RandGen(RandGen const&) = delete;
    RandGen& operator=(RandGen const&) = delete;

    RandGen();
    RandGen(RandGen&&) = default;
    RandGen& operator=(RandGen&&) = default;

    explicit RandGen(RandSeed seed);

    // Integers: [min, max]. Floats: [min, max).
    template <typename T>
    T gen(T min, T max) {
        if constexpr (std::integral<T>) {
            // uniform_int_distribution is [a, b]
            sb_assert(min <= max);
            return std::uniform_int_distribution<T>(min, max)(m_engine);
        } else {
            // uniform_real_distribution is [a, b) in theory, but can return b through rounding (LWG 2524)
            sb_assert(min < max);
            return std::uniform_real_distribution<T>(min, max)(m_engine);
        }
    }

    void reset(RandSeed seed);

    std::mt19937 m_engine;
};

Vector2f genRandPointInCircle(RandGen& rnd, Circle const& circle);
Vector2f genRandPointInRing(RandGen& rnd, Circle const& circle, f32 inner_ring_radius);

} // namespace slk
