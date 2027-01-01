// world_render_instance.hpp

#pragma once

#include "object.hpp"
#include "material.hpp"
#include "math.hpp"
#include "skin.hpp"
#include "render_instance_motion_type.hpp"
#include "types.hpp"

namespace triton
{
    class XWorldObject;

    struct SRenderInstanceGPULayout final
    {
        types::f32 use2D = 0.0f;
        types::s32 materialIndex = -1;
        types::s32 skinnedBoneBufferOffset = -1;
        types::f32 bounding_radius = 0.0f;
        cMatrix4 world = cMatrix4(1.0f);
    };

	struct SRenderInstance
	{
        types::u32                  instance_buffer_index;
        XWorldObject*               connected_object;

        explicit SRenderInstance(
            types::u32 instance_buffer_index,
            XWorldObject* connected_object
        ) : instance_buffer_index(instance_buffer_index),
            connected_object(connected_object) {}

        ~SRenderInstance() = default;

        void SetMaterialIndex(
            ERenderInstanceMotionType motion_type,
            types::s32 index
        ) const;

        void SetWorldMatrix(
            ERenderInstanceMotionType motion_type,
            const cMatrix4& world_matrix
        ) const;

        void SetBoundingRadius(
            ERenderInstanceMotionType motion_type, 
            types::f32 radius
        );

        void WriteStaging(
            ERenderInstanceMotionType motion_type,
            types::usize element_local_byte_offset,
            const void* data,
            types::usize byte_size
        ) const;
	};
}