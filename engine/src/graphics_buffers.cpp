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
        -1
    );

    _skinned_vertex_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Vertex,
        sizeof(SSkinnedVertexGPULayout),
        caps.skinnedVertexBufferSize,
        -1
    );

    _rigid_index_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Index,
        sizeof(u32),
        caps.staticIndexBufferSize,
        -1
    );

    _skinned_index_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Index,
        sizeof(u32),
        caps.skinnedIndexBufferSize,
        -1
    );

    _material_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SMaterialGPULayout),
        caps.maxRenderMaterialCount * sizeof(SMaterialGPULayout),
        0
    );

    _skinned_bone_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(cMatrix4),
        caps.maxSkinnedBoneCount * sizeof(cMatrix4),
        1
    );

    _draw_command_main_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        (EGPUBufferType)((dword)EGPUBufferType::Storage | (dword)EGPUBufferType::Indirect),
        sizeof(SRenderIndirectDrawCommand),
        sizeof(u32) + caps.render_group_count * sizeof(SRenderIndirectDrawCommand),
        2
    );

    _draw_command_shadow_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        (EGPUBufferType)((dword)EGPUBufferType::Storage | (dword)EGPUBufferType::Indirect),
        sizeof(SRenderIndirectDrawCommand),
        sizeof(u32) + caps.render_group_count * sizeof(SRenderIndirectDrawCommand),
        3
    );

    _visible_static_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(u32),
        caps.maxRenderStaticInstanceCount * sizeof(u32),
        4
    );

    _visible_dynamic_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(u32),
        caps.maxRenderDynamicInstanceCount * sizeof(u32),
        5
    );

    _render_group_to_cull_main_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(u32),
        caps.render_group_count * sizeof(u32),
        6
    );

    _render_group_to_cull_shadow_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(u32),
        caps.render_group_count * sizeof(u32),
        7
    );

    _camera_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SCameraGPULayout),
        caps.camera_count * sizeof(SCameraGPULayout),
        8
    );

    _render_group_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderGroupGPULayout),
        caps.render_group_count * sizeof(SRenderGroupGPULayout),
        9
    );

    _static_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderInstanceGPULayout),
        caps.maxRenderStaticInstanceCount * sizeof(SRenderInstanceGPULayout),
        10
    );

    _dynamic_instance_buffer = CCreator::Create<XGPUBuffer>(
        _context,
        EGPUBufferType::Storage,
        sizeof(SRenderInstanceGPULayout),
        caps.maxRenderDynamicInstanceCount * sizeof(SRenderInstanceGPULayout),
        11
    );
}

void triton::CGraphicsBuffers::Release()
{
    CCreator::Destroy<XGPUBuffer>(_visible_dynamic_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_visible_static_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_render_group_to_cull_shadow_buffer);
    CCreator::Destroy<XGPUBuffer>(_render_group_to_cull_main_buffer);
    CCreator::Destroy<XGPUBuffer>(_draw_command_main_buffer);
    CCreator::Destroy<XGPUBuffer>(_draw_command_shadow_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_bone_buffer);
    CCreator::Destroy<XGPUBuffer>(_material_buffer);
    CCreator::Destroy<XGPUBuffer>(_dynamic_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_static_instance_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_index_buffer);
    CCreator::Destroy<XGPUBuffer>(_rigid_index_buffer);
    CCreator::Destroy<XGPUBuffer>(_skinned_vertex_buffer);
    CCreator::Destroy<XGPUBuffer>(_rigid_vertex_buffer);
}