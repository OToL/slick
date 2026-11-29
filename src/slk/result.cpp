#include "result.hpp"

#include <cassert>

import std;

namespace slk {

std::unexpected<Status> fail(Status status) {
    assert(status != Status::OK);
    return std::unexpected(status);
}

} // namespace slk
