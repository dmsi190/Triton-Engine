// render_pass_present.hpp

#pragma once

#include "render_pass.hpp"
#include "gpu_render_pass_resource.hpp"
#include "gpu_pipeline_resource.hpp"
#include "gpu_binding_group_layout_resource.hpp"
#include "gpu_binding_group_resource.hpp"
#include "shader_texture_binding.hpp"
#include "rasterizer_state.hpp"

namespace triton
{
    class XRenderGroup;

    class XRenderPassPresent : public IRenderPass
    {
        TRITON_OBJECT(XRenderPassPresent)

        SGPURenderPassResource                          _gpu_render_pass;
        SGPUPipelineResource                            _gpu_pipeline;
        std::vector<SGPUBindingGroupLayoutResource>     _gpu_binding_group_layouts;
        std::vector<SGPUBindingGroupResource>           _gpu_binding_groups_array[2];
        std::vector<SShaderTextureBinding>              _input_textures = {};
        SViewport                                       _viewport = {};

    public:
        explicit XRenderPassPresent(
            const SMemAlloc& mem_alloc,
            cContext* context,
            XShader* shader,
            const SRenderPassSynchronizationInfo& sync_info
        );

        ~XRenderPassPresent() override;

        void Render() override;
    };
}