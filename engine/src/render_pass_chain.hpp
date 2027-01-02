// render_pass_chain.hpp

#pragma once

#include "object.hpp"
#include "math.hpp"

namespace triton
{
	class XRenderPassCulling;
	class XRenderPassGeometry;
	class XRenderTarget;
	class XShader;

	class XRenderPassChain : public iObject
	{
		TRITON_OBJECT(XRenderPassChain)

		XRenderPassCulling*			_culling_pass;
		XShader*					_opaque_rigid_phong_shader;
		XShader*					_opaque_rigid_pbr_shader;
		XRenderPassGeometry*		_opaque_rigid_pass;

	public:
		XRenderPassChain(
			const SMemAlloc& mem_alloc,
			cContext* context,
			XShader* culling_shader,
			XRenderTarget* opaque_render_target,
			const cVector4& opaque_render_target_clear_color,
			XShader* opaque_rigid_phong_shader,
			XShader* opaque_rigid_shader
		);

		~XRenderPassChain() override;

		void Execute();

		inline XRenderPassCulling* GetCullingPass() const
		{
			return _culling_pass;
		}

		inline XRenderPassGeometry* GetOpaqueRigidPass() const
		{
			return _opaque_rigid_pass;
		}
	};
}