// render_command_proxy.hpp

#pragma once

#include <vector>
#include <optional>
#include <functional>
#include "gpu_buffer_resource.hpp"
#include "gpu_shader_resource.hpp"
#include "shader_stage_bit_enum.hpp"
#include "shader_bytecode_files_struct.hpp"
#include "gpu_binding_group_layout_resource.hpp"
#include "gpu_binding_group_resource.hpp"
#include "gpu_pipeline_resource.hpp"
#include "gpu_render_target_resource.hpp"
#include "gpu_render_pass_resource.hpp"
#include "graphics_texture_usage_bit_enum.hpp"
#include "rasterizer_state.hpp"
#include "render_primitive_topology_enum.hpp"
#include "render_resource_usage_enum.hpp"
#include "vertex_buffer_format.hpp"
#include "object.hpp"
#include "render_command_buffer_type_enum.hpp"
#include "render_pipeline_stage_bit_enum.hpp"
#include "render_resource_access_bit_enum.hpp"
#include "render_image_aspect_bit_enum.hpp"
#include "render_image_layout_enum.hpp"

namespace triton
{
	class cContext;
	
	class CRenderCommandProxy final
	{
		inline static cContext* _context;

	public:
		static void SetContext(cContext* context);

		static SGPUBufferResource CreateBuffer(
			EGPUBufferType type,
			types::usize byte_size,
			types::boolean waitForResult = types::False
		);

		static void WriteBuffer(
			const SGPUBufferResource& buffer,
			types::usize offset,
			const types::u8* data,
			types::usize byte_size,
			types::boolean waitForResult = types::False
		);

		static void WriteBufferImmediate(
			const SGPUBufferResource& buffer,
			types::usize offset,
			const types::u8* data,
			types::usize byte_size,
			types::boolean waitForResult = types::False
		);

		static void DestroyBuffer(SGPUBufferResource& buffer, types::boolean waitForResult = types::False);

		static SGPUShaderResource CreateShader(
			EShaderStageBit stage_mask,
			const SShaderBytecodeFiles& files,
			types::boolean waitForResult = types::False
		);

		static void DestroyShader(SGPUShaderResource& shader, types::boolean waitForResult = types::False);

		static SGPUBindingGroupLayoutResource CreateBindingGroupLayout(
			const std::vector<SRenderBindingGroupBinding>& bindings,
			types::boolean waitForResult = types::False
		);

		static void DestroyBindingGroupLayout(
			SGPUBindingGroupLayoutResource& binding_group_layout,
			types::boolean waitForResult = types::False
		);

		static SGPUBindingGroupResource CreateBindingGroup(
			types::u32 index,
			const SGPUBindingGroupLayoutResource& layout,
			const std::vector<SRenderBindingGroupBinding>& buffers_to_bind,
			const std::vector<SRenderBindingGroupBinding>& textures_to_bind,
			types::boolean waitForResult = types::False
		);

		static void DestroyBindingGroup(
			SGPUBindingGroupResource& binding_group,
			types::boolean waitForResult = types::False
		);

		static SGPUPipelineResource CreatePipeline(
			const SGPUShaderResource& shader,
			const std::vector<SGPUBindingGroupLayoutResource>& bindingGroupLayouts,
			types::boolean bUsePushConstants,
			const std::optional<std::reference_wrapper<SViewport>> viewport = std::nullopt,
			std::optional<std::reference_wrapper<SGPURenderTargetResource>> renderTarget = std::nullopt,
			const std::optional<std::reference_wrapper<SGPURenderPassResource>> renderPass = std::nullopt,
			ERenderPrimitiveTopology primitiveTopology = ERenderPrimitiveTopology::Unknown,
			EVertexBufferFormat vertexBufferFormat = EVertexBufferFormat::Unknown,
			types::boolean waitForResult = types::False
		);

		static void DestroyPipeline(SGPUPipelineResource& pipeline, types::boolean waitForResult = types::False);

		static SGPURenderPassResource CreateRenderPass(
			const SGPURenderTargetResource& render_target_resource,
			types::boolean clear_render_target,
			const cVector4& clear_color,
			const types::f32 clear_depth,
			types::boolean waitForResult = types::False
		);

		static void DestroyRenderPass(
			const SGPURenderPassResource& render_pass,
			types::boolean waitForResult = types::False
		);

		static SGPURenderTargetResource CreateRenderTarget(
			const std::vector<std::reference_wrapper<SGPUTextureResource>>& color_attachments,
			const SGPUTextureResource& depth_attachment,
			types::boolean waitForResult = types::False
		);

		static void DestroyRenderTarget(
			const SGPURenderTargetResource& render_target,
			types::boolean waitForResult = types::False
		);

		static SGPUTextureResource CreateTexture(
			types::boolean create_sampler,
			ETextureFormat format,
			ETextureUsageBit usage_mask,
			ETextureDimension dimension,
			const cVector3& size,
			types::boolean waitForResult = types::False
		);

		static void WriteTexture(
			const SGPUTextureResource& texture,
			const void* data,
			types::boolean waitForResult = types::False
		);

		static void GenerateTextureMips(const SGPUTextureResource& texture, types::boolean waitForResult = types::False);

		static void DestroyTexture(const SGPUTextureResource& texture, types::boolean waitForResult = types::False);

		static void Dispatch(
			const SGPUPipelineResource& pipeline,
			const std::vector<SGPUBindingGroupResource>& binding_groups,
			const cVector3& work_group_count,
			types::boolean waitForResult = types::False
		);

		static void FinalizeSwapchain(
			const SGPUTextureResource& present_texture,
			types::boolean waitForResult = types::False
		);

		static void ReleaseSwapchainResources(types::boolean waitForResult = types::False);

		static void ExecuteBufferBarrier(
			const SGPUBufferResource& buffer,
			ERenderPipelineStageBit src_stage,
			ERenderPipelineStageBit dst_stage,
			ERenderResourceAccessBit src_access,
			ERenderResourceAccessBit dst_access,
			types::boolean waitForResult = types::False
		);

		static void ExecuteImageBarrier(
			const SGPUTextureResource& buffer,
			ERenderPipelineStageBit src_stage,
			ERenderPipelineStageBit dst_stage,
			ERenderResourceAccessBit src_access,
			ERenderResourceAccessBit dst_access,
			ERenderImageAspectBit aspect,
			ERenderImageLayout src_layout,
			ERenderImageLayout dst_layout,
			types::boolean waitForResult = types::False
		);
	};
}