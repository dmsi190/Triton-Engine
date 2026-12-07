// graphics_buffers.cpp

#include "graphics_buffers.hpp"
#include "render_command_proxy.hpp"
#include "render_indirect_draw_command_struct.hpp"
#include "context.hpp"
#include "engine.hpp"
#include "application.hpp"
#include "world_render_instance.hpp"
#include "creator.hpp"
#include "gpu_buffer.hpp"
#include "vertex.hpp"
#include "camera.hpp"
#include "world_render_group.hpp"

using namespace types;

void triton::CGraphicsBuffers::Initialize(cContext* context)
{
	_context = context;

    const SCapabilities& caps = _context->GetSubsystem<XEngine>()->GetApplication()->GetCapabilities();

    _rigid_vertex_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Vertex,
        sizeof(SRigidVertexGPULayout),
        caps.staticVertexBufferSize,
        0
    );

    _skinned_vertex_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Vertex,
        sizeof(SSkinnedVertexGPULayout),
        caps.skinnedVertexBufferSize,
        0
    );

    _rigid_index_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Index,
        sizeof(u32),
        caps.staticIndexBufferSize,
        0
    );

    _skinned_index_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Index,
        sizeof(u32),
        caps.skinnedIndexBufferSize,
        0
    );

    _static_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderInstanceGPULayout),
        caps.maxRenderStaticInstanceCount * sizeof(SRenderInstanceGPULayout),
        0
    );

    _dynamic_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderInstanceGPULayout),
        caps.maxRenderDynamicInstanceCount * sizeof(SRenderInstanceGPULayout),
        1
    );

    _material_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(XMaterial::TGPULayout),
        caps.maxRenderMaterialCount * sizeof(XMaterial::TGPULayout),
        2
    );

    _skinned_bone_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(cMatrix4),
        caps.maxSkinnedBoneCount * sizeof(cMatrix4),
        3
    );

    _camera_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(XCamera::TGPULayout),
        caps.camera_count * sizeof(XCamera::TGPULayout),
        4
    );

    _render_group_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderGroupGPULayout),
        caps.render_group_count * sizeof(SRenderGroupGPULayout),
        5
    );

    _main_indirect_draw_commands_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        sizeof(u32) + caps.render_group_count * sizeof(SRenderIndirectDrawCommand)
    );

    _shadow_indirect_draw_commands_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        sizeof(u32) + caps.render_group_count * sizeof(SRenderIndirectDrawCommand)
    );

    _main_command_render_group_indices_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        caps.render_group_count * sizeof(u32)
    );

    _shadow_command_render_group_indices_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        caps.render_group_count * sizeof(u32)
    );

    _visible_render_static_indices_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        caps.maxRenderStaticInstanceCount * sizeof(u32)
    );

    _visible_render_dynamic_indices_buffer = CRenderCommandProxy::CreateBuffer(
        EGPUBufferType::Storage,
        caps.maxRenderDynamicInstanceCount * sizeof(u32)
    );
}

void triton::CGraphicsBuffers::Release()
{
    CRenderCommandProxy::DestroyBuffer(_visible_render_dynamic_indices_buffer);
    CRenderCommandProxy::DestroyBuffer(_visible_render_static_indices_buffer);
    CRenderCommandProxy::DestroyBuffer(_shadow_command_render_group_indices_buffer);
    CRenderCommandProxy::DestroyBuffer(_main_command_render_group_indices_buffer);
    CRenderCommandProxy::DestroyBuffer(_shadow_indirect_draw_commands_buffer);
    CRenderCommandProxy::DestroyBuffer(_main_indirect_draw_commands_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_bone_buffer);
    CCreator::Destroy<XGPUBuffer>(_material_buffer);
    CCreator::Destroy<XGPUBuffer>(_dynamic_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_static_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_index_buffer);
    CCreator::Destroy<XGPUBuffer>(_rigid_index_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_vertex_buffer);
    CCreator::Destroy<XGPUBuffer>(_rigid_vertex_buffer);
}