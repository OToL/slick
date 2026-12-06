#pragma once

#include "base.hpp"
#include "platform.hpp"

#if SB_PLATFORM_MACOS
#   define sb_debugbreak() __builtin_debugtrap()
#else
#   error "not implemented"
#endif

#define sb_debugbreak_if_debugging() do{if(slk::isDebuggerPresent()){__builtin_debugtrap();}}while(0)

namespace slk {

b8 isDebuggerPresent();

}
