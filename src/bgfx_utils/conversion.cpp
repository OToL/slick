#include "conversion.h"

namespace bgfx_utils {

bx::Vec3 toBxVec3(slk::Vector3f slk_vec)
{
    return {slk_vec.m_x, slk_vec.m_y, slk_vec.m_z};
}

slk::Vector3f toSlkVec3(bx::Vec3 bx_vec)
{
    return {bx_vec.x, bx_vec.y, bx_vec.z};
}

slk::ENdcDepth toSlkNdcDepth(bgfx::Caps const& caps)
{
    return caps.homogeneousDepth ? slk::ENdcDepth::MINUS_ONE_TO_ONE : slk::ENdcDepth::ZERO_TO_ONE;
}

}

