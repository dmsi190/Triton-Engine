// render_pass_chain.cpp

#include "render_pass_chain.hpp"
#include "creator.hpp"
#include "rasterizer_state.hpp"
#include "render_target.hpp"
#include "render_primitive_topology_enum.hpp"
#include "render_pass_culling.hpp"
#include "render_pass_geometry.hpp"

using namespace types;

triton::XRenderPassChain::XRenderPassChain(
	const SMemAlloc& mem_alloc,
	cContext* context,
	XShader* culling_shader,
	XRenderTarget* opaque_render_target,
	const cVector4& opaque_render_target_clear_color,
    XShader* opaque_rigid_phong_shader,
	XShader* opaque_rigid_pbr_shader
) : iObject(mem_alloc, context),
    _opaque_rigid_phong_shader(opaque_rigid_phong_shader),
    _opaque_rigid_pbr_shader(opaque_rigid_pbr_shader)
{
    _culling_pass = CCreator::Create<XRenderPassCulling>(
        _context,
        culling_shader
    );

    SViewport viewport;
    viewport.rect = cVector4(
        0,
        0,
        opaque_render_target->GetColorAttachmentSize(0).GetX(),
        opaque_render_target->GetColorAttachmentSize(0).GetY()
    );

    _opaque_rigid_pass = CCreator::Create<XRenderPassGeometry>(
        _context,
        opaque_render_target,
        True,
        opaque_render_target_clear_color,
        1.0f,
        opaque_rigid_pbr_shader,
        ERenderPrimitiveTopology::TriangleList,
        viewport
    );
}

triton::XRenderPassChain::~XRenderPassChain()
{
    CCreator::Destroy<XRenderPassGeometry>(_opaque_rigid_pass);
    CCreator::Destroy<XRenderPassCulling>(_culling_pass);
}

void triton::XRenderPassChain::Execute()
{
    _culling_pass->Render();
    _opaque_rigid_pass->Render();
}