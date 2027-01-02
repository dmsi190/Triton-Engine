// render_pass.hpp

#pragma once

#include <vector>
#include "object.hpp"
#include "render_pass_type_enum.hpp"
#include "render_pipeline_stage_bit_enum.hpp"
#include "render_resource_access_bit_enum.hpp"
#include "render_image_aspect_bit_enum.hpp"
#include "render_image_layout_enum.hpp"
#include "types.hpp"

namespace triton
{
    class cContext;
    class XShader;
    struct SGPUResource;

    struct SSynchronizedResource
    {
        SGPUResource* resource;
        ERenderPipelineStageBit src_stage;
        ERenderPipelineStageBit dst_stage;
        ERenderResourceAccessBit src_access;
        ERenderResourceAccessBit dst_access;
    };

    struct SSynchronizedBufferResource : public SSynchronizedResource {};

    struct SSynchronizedTextureResource : public SSynchronizedResource
    {
        ERenderImageAspectBit aspect;
        ERenderImageLayout src_layout;
        ERenderImageLayout dst_layout;
    };

    struct SRenderPassSynchronizationInfo final
    {
        types::boolean enabled;
        std::vector<SSynchronizedBufferResource> buffers;
        std::vector<SSynchronizedTextureResource> textures;
    };

	class IRenderPass : public iObject
	{
        TRITON_OBJECT(IRenderPass)

    protected:
        ERenderPassType                     _type;
        XShader*                            _shader;
        SRenderPassSynchronizationInfo      _pre_sync;
        SRenderPassSynchronizationInfo      _post_sync;

        void Synchronize(const SRenderPassSynchronizationInfo& sync_info);
        
    public:
        explicit IRenderPass(
            const SMemAlloc& mem_alloc,
            cContext* context,
            ERenderPassType type,
            XShader* shader,
            const SRenderPassSynchronizationInfo& pre_sync,
            const SRenderPassSynchronizationInfo& post_sync
        ) :
            iObject(mem_alloc, context),
            _type(type),
            _shader(shader),
            _pre_sync(pre_sync),
            _post_sync(post_sync) {}

        ~IRenderPass() override = default;

        virtual void Render() = 0;

        inline XShader* GetShader() { return _shader; }
	};
}