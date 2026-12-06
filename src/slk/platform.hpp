#pragma once

#if defined(__APPLE__)
#   include <TargetConditionals.h>

#   define SB_PLATFORM_APPLE   1
#   define SB_PLATFORM_UNIX    1
#   define SB_PLATFORM_MACOS   TARGET_OS_OSX
#   define SB_PLATFORM_WINDOWS 0
#   define SB_PLATFORM_LINUX   0

#else
#   error "not supported"
#endif

#if defined(__clang__)
#   define SB_COMPILER_CLANG 1
#   define SB_COMPILER_MSVC  0
#   define SB_COMPILER_GCC   0
#elif defined(_MSC_VER)
#   define SB_COMPILER_CLANG 0
#   define SB_COMPILER_MSVC  1
#   define SB_COMPILER_GCC   0
#elif defined(__GNUC__)
#   define SB_COMPILER_CLANG 0
#   define SB_COMPILER_MSVC  0
#   define SB_COMPILER_GCC   1
#else
#   error "Unsupported compiler"
#endif

