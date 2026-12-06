add_library(slk
    color.cpp
    camera.cpp
    api.cpp
    result.cpp
    debug.cpp
    diagnostics.cpp
    core_api.cpp
    input/input_api.cpp
    math/curves.cpp
    math/math.cpp
    math/rand.cpp
    math/math_graphics.cpp
    math/intersection.cpp)

target_compile_options(slk PUBLIC 
    -Wundef-prefix=TARGET_OS_,SB_PLATFORM_
    -Werror=undef-prefix)

target_compile_options(slk PRIVATE
    -Werror
    -Wall 
    -Wextra

    -Wno-gnu-anonymous-struct
    -Wno-nested-anon-types
    -Wno-unknown-pragmas)

# specify extern libs as System includes to avoid/silent compilation warnings
target_include_directories(slk SYSTEM PRIVATE
    ${SLICK_EXTERN_INCLUDE_DIR})

target_include_directories(slk PUBLIC
    ${SLICK_SRC_DIR})

set_target_properties(slk PROPERTIES
    CXX_STANDARD 26
    CXX_STANDARD_REQUIRED ON
    CXX_EXTENSIONS OFF)

