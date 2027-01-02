// render_pass_culling.cpp

#include <algorithm>
#include "render_pass_culling.hpp"
#include "render_command_proxy.hpp"
#include "context.hpp"
#include "application.hpp"
#include "graphics_buffers.hpp"
#include "creator.hpp"
#include "gpu_buffer.hpp"
#include "shader.hpp"
#include "world_render_group.hpp"

#include "input_backend.hpp"

using namespace types;

triton::XRenderPassCulling::XRenderPassCulling(
    const SMemAlloc& mem_alloc,
    cContext* context,
    XShader* shader,
    const SRenderPassSynchronizationInfo& pre_sync,
    const SRenderPassSynchronizationInfo& post_sync
) :
    IRenderPass(mem_alloc, context, ERenderPassType::Culling, shader, pre_sync, post_sync),
    _binding_group_layout(SGPUBindingGroupLayoutResource::Invalid()),
    _binding_groups(),
    _pipeline(SGPUPipelineResource::Invalid())
{
    const SCapabilities& caps = _context->GetSubsystem<XEngine>()->GetApplication()->GetCapabilities();

    std::vector<SRenderBindingGroupBinding>* bindings =
        new std::vector<SRenderBindingGroupBinding>();

    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetDrawCommandMainBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetDrawCommandMainBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetDrawCommandShadowBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetDrawCommandShadowBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetRenderGroupToCullMainBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetRenderGroupToCullMainBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetRenderGroupToCullShadowBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetRenderGroupToCullShadowBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetCameraBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetCameraBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetRenderGroupBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetRenderGroupBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetStaticInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetStaticInstanceBuffer()->GetGPUResource()
        )
    );
    bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetDynamicInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Compute,
            (SGPUResource*)&CGraphicsBuffers::GetDynamicInstanceBuffer()->GetGPUResource()
        )
    );

    _binding_group_layout = CRenderCommandProxy::CreateBindingGroupLayout(*bindings, True);

    _binding_groups.push_back(
        CRenderCommandProxy::CreateBindingGroup(
            0,
            _binding_group_layout,
            *bindings,
            {},
            True
        )
    );

    delete bindings;

    std::vector<SGPUBindingGroupLayoutResource>* binding_group_layouts =
        new std::vector<SGPUBindingGroupLayoutResource>();

    binding_group_layouts->push_back(_binding_group_layout);

    _pipeline = CRenderCommandProxy::CreatePipeline(
        _shader->GetGPUResource(),
        *binding_group_layouts,
        False,
        std::nullopt,
        std::nullopt,
        std::nullopt,
        ERenderPrimitiveTopology::Unknown,
        EVertexBufferFormat::Unknown,
        True
    );

    delete binding_group_layouts;
}

triton::XRenderPassCulling::~XRenderPassCulling()
{
    CRenderCommandProxy::DestroyPipeline(_pipeline, True);
    CRenderCommandProxy::DestroyBindingGroup(_binding_groups.at(0), True);
    CRenderCommandProxy::DestroyBindingGroupLayout(_binding_group_layout, True);

    CCreator::Destroy<XShader>(_shader);

    _binding_groups.clear();
}

void triton::XRenderPassCulling::Render()
{
    const usize element_count = _render_groups_to_cull.size();

    if (!element_count)
        return;

    // TODO: get this values from real limits of Vulkan or any other graphics backend
    // ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    // VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
    const usize max_groups_x = 65535;
    const usize max_groups_y = 65535;
    const usize max_groups_z = 65535;

    const usize groups = element_count;

    const usize x = std::min(groups, max_groups_x);
    const usize remaining_y = (groups + x - 1) / x;
    const usize y = std::min(remaining_y, max_groups_y);
    const usize remaining_z = (remaining_y + y - 1) / y;
    const usize z = remaining_z;

    if (z > max_groups_z)
        return;

    const cVector3 dispatch_count = cVector3(x, y, z);

    static bool toggle = false;

    if (_context->GetBackend<IInputBackend>()->GetKey(EKeyCode::F) == EKeyState::Pressed)
        toggle = !toggle;

    if (!toggle)
        return;

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetDrawCommandMainBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::DrawIndirect,
        ERenderPipelineStageBit::Transfer,
        ERenderResourceAccessBit::IndirectCommandRead,
        ERenderResourceAccessBit::TransferWrite
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Vertex,
        ERenderPipelineStageBit::Compute,
        ERenderResourceAccessBit::ShaderRead,
        ERenderResourceAccessBit::ShaderWrite
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Vertex,
        ERenderPipelineStageBit::Compute,
        ERenderResourceAccessBit::ShaderRead,
        ERenderResourceAccessBit::ShaderWrite
    );

    CGraphicsBuffers::GetDrawCommandMainBuffer()->Write(
        0,
        (u8*)&_zero32,
        sizeof(u32)
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetDrawCommandMainBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Transfer,
        ERenderPipelineStageBit::Compute,
        ERenderResourceAccessBit::TransferWrite,
        ERenderResourceAccessBit::ShaderWrite
    );

    CRenderCommandProxy::Dispatch(
        _pipeline,
        _binding_groups,
        dispatch_count
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetDrawCommandMainBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Compute,
        ERenderPipelineStageBit::DrawIndirect,
        ERenderResourceAccessBit::ShaderWrite,
        ERenderResourceAccessBit::IndirectCommandRead
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Compute,
        ERenderPipelineStageBit::Vertex,
        ERenderResourceAccessBit::ShaderWrite,
        ERenderResourceAccessBit::ShaderRead
    );

    CRenderCommandProxy::ExecuteBufferBarrier(
        CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetGPUResource(),
        ERenderPipelineStageBit::Compute,
        ERenderPipelineStageBit::Vertex,
        ERenderResourceAccessBit::ShaderWrite,
        ERenderResourceAccessBit::ShaderRead
    );
}

void triton::XRenderPassCulling::UpdateRenderGroups(const std::vector<XRenderGroup*>& render_groups_to_cull)
{
    _render_groups_to_cull = render_groups_to_cull;

    for (usize i = 0; i < _render_groups_to_cull.size(); ++i)
    {
        const u32 buffer_index = _render_groups_to_cull.at(i)->GetBufferIndex();

        CGraphicsBuffers::GetRenderGroupToCullMainBuffer()->WriteStaging(
            i,
            0,
            &buffer_index,
            sizeof(u32)
        );
    }
}