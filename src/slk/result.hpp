#pragma once

#include "core.hpp"

import std;

namespace slk {

enum class [[nodiscard]] Status : u8 {
    OK,
    NOT_FOUND,
    OUT_OF_MEMORY,
};

// for functions that also return a value; mark them [[nodiscard]] and fail through slk::fail
template<typename T>
using Result = std::expected<T, Status>;

// single entry point for every failure: put a breakpoint here to catch them all
[[gnu::cold]] std::unexpected<Status> fail(Status status);

} // namespace slk
