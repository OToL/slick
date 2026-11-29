#pragma once

#include <bgfx/bgfx.h>
#include <bx/math.h>
#include <slk/math/math.hpp>
#include <slk/math/vector3.hpp>

namespace bgfx_utils {

bx::Vec3 toBxVec3(slk::Vector3f slk_vec);

slk::Vector3f toSlkVec3(bx::Vec3 bx_vec);

// NDC depth range expected by the active renderer
slk::ENdcDepth toSlkNdcDepth(bgfx::Caps const& caps);


}


