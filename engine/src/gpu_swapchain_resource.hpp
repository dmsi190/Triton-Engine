// gpu_swapchain_resource.hpp

#pragma once

#include "gpu_resource.hpp"
#include "gpu_render_target_resource.hpp"
#include "gpu_render_pass_resource.hpp"
#include "gpu_shader_resource.hpp"
#include "gpu_pipeline_resource.hpp"
#include "types.hpp"

namespace triton
{
	struct SGPUSwapchainResource : public SGPUResource
	{
        cVector2                                        size;
        types::qword                                    format;
		std::vector<SGPURenderTargetResource>           render_targets;
        std::vector<SGPURenderPassResource>             render_passes;
		SGPUShaderResource								shader;
		SGPUBindingGroupLayoutResource					binding_group_layout;
		std::vector<SGPUBindingGroupResource>			binding_groups;
        std::vector<SGPUPipelineResource>	            pipelines;
        std::vector<types::qword>           			image_available_semaphores;
        std::vector<types::qword> 						render_finished_semaphores;
        std::vector<types::qword> 						fences;
		SGPUTextureResource								present_texture;

        explicit SGPUSwapchainResource(
            types::qword instance,
            const cVector2& size,
            types::qword format,
            const std::vector<SGPURenderTargetResource>& render_targets,
            const std::vector<SGPURenderPassResource>& render_passes,
            const SGPUShaderResource& shader,
            const SGPUBindingGroupLayoutResource& binding_group_layout,
            const std::vector<SGPUBindingGroupResource>& binding_groups,
            const std::vector<SGPUPipelineResource>& pipelines,
            const std::vector<types::qword>& image_available_semaphores,
            const std::vector<types::qword>& render_finished_semaphores,
            const std::vector<types::qword>& fences,
            const SGPUTextureResource& present_texture
        ) :
            SGPUResource(instance, 0),
            size(size),
            format(format),
            render_targets(render_targets),
            render_passes(render_passes),
            shader(shader),
            binding_group_layout(binding_group_layout),
            binding_groups(binding_groups),
            pipelines(pipelines),
            image_available_semaphores(image_available_semaphores),
            render_finished_semaphores(render_finished_semaphores),
            fences(fences),
            present_texture(present_texture) {}

        ~SGPUSwapchainResource() override = default;

        static SGPUSwapchainResource Invalid()
        {
            return SGPUSwapchainResource(
                0,
                SGPURenderTargetResource::Invalid(),
                SGPURenderPassResource::Invalid(),
                SGPUShaderResource::Invalid(),
                SGPUBindingGroupLayoutResource::Invalid(),
                SGPUBindingGroupResource::Invalid(),
                SGPUPipelineResource::Invalid(),
                0,
                0,
                0,
                SGPUTextureResource::Invalid()
            );
        }
	};
}