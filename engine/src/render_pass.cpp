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
			*sync_buffer.resource,
			sync_buffer.src_stage,
			sync_buffer.dst_stage,
			sync_buffer.src_access,
			sync_buffer.dst_access
		);
	}
}