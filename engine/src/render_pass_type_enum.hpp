// render_pass_type_enum.hpp

#pragma once

namespace triton
{
    enum class ERenderPassType
    {
        None,
        Clear,
        Culling,
        Geometry,
        Text,
        Processing
    };
}