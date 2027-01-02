// render_pass_culling.hpp

#pragma once

#include "render_pass.hpp"
#include "gpu_buffer_resource.hpp"
#include "gpu_shader_resource.hpp"
#include "gpu_pipeline_resource.hpp"
#include "gpu_binding_group_layout_resource.hpp"
#include "gpu_binding_group_resource.hpp"

namespace triton
{
    class XRenderGroup;

    class XRenderPassCulling : public IRenderPass
    {
        TRITON_OBJECT(XRenderPassCulling)

        SGPUBindingGroupLayoutResource                  _binding_group_layout;
        std::vector<SGPUBindingGroupResource>           _binding_groups;
        SGPUPipelineResource                            _pipeline;
        std::vector<XRenderGroup*>                      _render_groups_to_cull;
        types::u32                                      _zero32 = 0;

    public:
        explicit XRenderPassCulling(
            const SMemAlloc& mem_alloc,
            cContext* context,
            XShader* shader,
            const SRenderPassSynchronizationInfo& pre_sync,
            const SRenderPassSynchronizationInfo& post_sync
        );

        ~XRenderPassCulling() override;

        void Render() override;

        void UpdateRenderGroups(const std::vector<XRenderGroup*>& render_groups_to_cull);
    };
}