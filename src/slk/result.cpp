#include "result.hpp"

#include "diagnostics.hpp"

import std;

namespace slk {

std::unexpected<Status> fail(Status status) {
    sb_warn(status != Status::OK, "Invalid unexpected Status");
    return std::unexpected(status);
}

} // namespace slk
