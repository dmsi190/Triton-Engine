// render_pass_chain.hpp

#pragma once

#include <vector>
#include "object.hpp"

namespace triton
{
	class IRenderPass;

	class XRenderPassChain : public iObject
	{
		TRITON_OBJECT(XRenderPassChain)

		IRenderPass*				_culling_pass;
		IRenderPass*				_opaque_rigid_pass;

	public:
		XRenderPassChain(
			const SMemAlloc& mem_alloc,
			cContext* context,
			IRenderPass* culling_pass,
			IRenderPass* opaque_rigid_pass
		) : iObject(mem_alloc, context),
			_culling_pass(culling_pass),
			_opaque_rigid_pass(opaque_rigid_pass) {}

		~XRenderPassChain() override = default;
	};
}