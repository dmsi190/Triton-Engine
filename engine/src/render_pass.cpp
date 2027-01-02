// render_pass.cpp

#include "render_pass.hpp"
#include "render_command_proxy.hpp"

using namespace types;

void triton::IRenderPass::Synchronize(const SRenderPassSynchronizationInfo& sync_info)
{
	if (sync_info.enabled == False)
		return;

	for (auto& sync_buffer : sync_info.buffers)
	{
		CRenderCommandProxy::ExecuteBufferBarrier(
			*(SGPUBufferResource*)sync_buffer.resource,
			sync_buffer.src_stage,
			sync_buffer.dst_stage,
			sync_buffer.src_access,
			sync_buffer.dst_access
		);
	}

	for (auto& sync_texture : sync_info.textures)
	{
		CRenderCommandProxy::ExecuteImageBarrier(
			*(SGPUTextureResource*)sync_texture.resource,
			sync_texture.src_stage,
			sync_texture.dst_stage,
			sync_texture.src_access,
			sync_texture.dst_access,
			sync_texture.aspect,
			sync_texture.src_layout,
			sync_texture.dst_layout
		);
	}
}