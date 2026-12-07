#pragma once

#include "base.hpp"
#include "platform.hpp"

#if SB_PLATFORM_MACOS
#   define sb_debugbreak() __builtin_debugtrap()
#else
#   error "not implemented"
#endif

#define sb_debugbreak_if_debugging() (slk::isDebuggerPresent()?sb_debugbreak():void())

namespace slk {

b8 isDebuggerPresent();

}
