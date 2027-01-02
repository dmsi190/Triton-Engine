// render_command_proxy.cpp

#include "render_command_proxy.hpp"
#include "context.hpp"
#include "engine.hpp"
#include "synchronization.hpp"
#include "creator.hpp"

using namespace types;

void triton::CRenderCommandProxy::SetContext(cContext* context)
{
	_context = context;
}

triton::SGPUBufferResource triton::CRenderCommandProxy::CreateBuffer(
	EGPUBufferType type,
	usize byte_size,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_BUFFER,
        (cpuword)type,
        (cpuword)byte_size
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUBufferResource>();
    else
        return SGPUBufferResource::Invalid();
}

void triton::CRenderCommandProxy::WriteBuffer(
    const SGPUBufferResource& buffer,
    types::usize offset,
    const types::u8* data,
    types::usize byte_size,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::WriteBuffer,
        (cpuword)&buffer,
        (cpuword)offset,
        (cpuword)data,
        (cpuword)byte_size
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::WriteBufferImmediate(
    const SGPUBufferResource& buffer,
    usize offset,
    const u8* data,
    usize byte_size,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::WriteBufferImmediate,
        (cpuword)&buffer,
        (cpuword)offset,
        (cpuword)data,
        (cpuword)byte_size
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::DestroyBuffer(SGPUBufferResource& buffer, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_BUFFER,
        (cpuword)&buffer
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPUShaderResource triton::CRenderCommandProxy::CreateShader(
    EShaderStageBit stage_mask,
    const SShaderBytecodeFiles& files,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_SHADER,
        (cpuword)stage_mask,
        (cpuword)&files
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUShaderResource>();
    else
        return SGPUShaderResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyShader(SGPUShaderResource& shader, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_SHADER,
        (cpuword)&shader
    ));
    
    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPUBindingGroupLayoutResource triton::CRenderCommandProxy::CreateBindingGroupLayout(
    const std::vector<SRenderBindingGroupBinding>& bindings,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CreateBindingGroupLayout,
        (cpuword)&bindings
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUBindingGroupLayoutResource>();
    else
        return SGPUBindingGroupLayoutResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyBindingGroupLayout(
    SGPUBindingGroupLayoutResource& binding_group_layout,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DestroyBindingGroupLayout,
        (cpuword)&binding_group_layout
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPUBindingGroupResource triton::CRenderCommandProxy::CreateBindingGroup(
    u32 index,
    const SGPUBindingGroupLayoutResource& layout,
    const std::vector<SRenderBindingGroupBinding>& buffers_to_bind,
    const std::vector<SRenderBindingGroupBinding>& textures_to_bind,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CreateBindingGroup,
        (cpuword)index,
        (cpuword)&layout,
        (cpuword)&buffers_to_bind,
        (cpuword)&textures_to_bind
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUBindingGroupResource>();
    else
        return SGPUBindingGroupResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyBindingGroup(SGPUBindingGroupResource& binding_group, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DestroyBindingGroup,
        (cpuword)&binding_group
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPUPipelineResource triton::CRenderCommandProxy::CreatePipeline(
    const SGPUShaderResource& shader,
    const std::vector<SGPUBindingGroupLayoutResource>& bindingGroupLayouts,
    types::boolean bUsePushConstants,
    const std::optional<std::reference_wrapper<SViewport>> viewport,
    std::optional<std::reference_wrapper<SGPURenderTargetResource>> renderTarget,
    const std::optional<std::reference_wrapper<SGPURenderPassResource>> renderPass,
    ERenderPrimitiveTopology primitiveTopology,
    EVertexBufferFormat vertexBufferFormat,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_PIPELINE,
        (cpuword)&shader,
        (cpuword)&bindingGroupLayouts,
        (cpuword)bUsePushConstants,
        (cpuword)(viewport.has_value() ? &viewport->get() : 0),
        (cpuword)(renderTarget.has_value() ? &renderTarget->get() : 0),
        (cpuword)(renderPass.has_value() ? &renderPass->get() : 0),
        (cpuword)primitiveTopology,
        (cpuword)vertexBufferFormat
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUPipelineResource>();
    else
        return SGPUPipelineResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyPipeline(SGPUPipelineResource& pipeline, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_PIPELINE,
        (cpuword)&pipeline
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPURenderPassResource triton::CRenderCommandProxy::CreateRenderPass(
    const SGPURenderTargetResource& render_target_resource,
    boolean clear_render_target,
    const cVector4& clear_color,
    const f32 clear_depth,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_RENDER_PASS,
        (cpuword)&render_target_resource,
        (cpuword)clear_render_target,
        (cpuword)&clear_color,
        (cpuword)&clear_depth
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPURenderPassResource>();
    else
        return SGPURenderPassResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyRenderPass(const SGPURenderPassResource& render_pass, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_RENDER_PASS,
        (cpuword)&render_pass
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPURenderTargetResource triton::CRenderCommandProxy::CreateRenderTarget(
    const std::vector<std::reference_wrapper<SGPUTextureResource>>& color_attachments,
    const SGPUTextureResource& depth_attachment,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_RENDER_TARGET,
        (cpuword)color_attachments.size(),
        (cpuword)color_attachments.data(),
        (cpuword)&depth_attachment
    ));

    if (waitForResult == True)
        return _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPURenderTargetResource>();
    else
        return SGPURenderTargetResource::Invalid();
}

void triton::CRenderCommandProxy::DestroyRenderTarget(const SGPURenderTargetResource& render_target, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_RENDER_TARGET,
        (cpuword)&render_target
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

triton::SGPUTextureResource triton::CRenderCommandProxy::CreateTexture(
    boolean create_sampler,
    ETextureFormat format,
    ETextureUsageBit usage_mask,
    ETextureDimension dimension,
    const cVector3& size,
    boolean waitForResult
)
{
    cVector3* size_ptr = new cVector3(size);

    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::CREATE_TEXTURE,
        (cpuword)create_sampler,
        (cpuword)format,
        (cpuword)usage_mask,
        (cpuword)ETextureDimension::Texture2D,
        (cpuword)size_ptr
    ));

    if (waitForResult == True)
    {
        SGPUTextureResource result = _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<SGPUTextureResource>();

        delete size_ptr;

        return result;
    }
    else
    {
        return SGPUTextureResource::Invalid();
    }
}

void triton::CRenderCommandProxy::WriteTexture(const SGPUTextureResource& texture, const void* data, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::WRITE_TEXTURE,
        (cpuword)&texture,
        (cpuword)data
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::GenerateTextureMips(const SGPUTextureResource& texture, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::GENERATE_TEXTURE_MIPS,
        (cpuword)&texture
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::DestroyTexture(const SGPUTextureResource& texture, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::DESTROY_TEXTURE,
        (cpuword)&texture
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::Dispatch(
    const SGPUPipelineResource& pipeline,
    const std::vector<SGPUBindingGroupResource>& binding_groups,
    const cVector3& work_group_count,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::Dispatch,
        (cpuword)&pipeline,
        (cpuword)&binding_groups,
        (cpuword)work_group_count.GetX(),
        (cpuword)work_group_count.GetY(),
        (cpuword)work_group_count.GetZ()
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::FinalizeSwapchain(const SGPUTextureResource& present_texture, boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::FinalizeSwapchain,
        (cpuword)&present_texture
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::ReleaseSwapchainResources(boolean waitForResult)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::ReleaseSwapchainResources
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::ExecuteBufferBarrier(
    const SGPUBufferResource& buffer,
    ERenderPipelineStageBit src_stage,
    ERenderPipelineStageBit dst_stage,
    ERenderResourceAccessBit src_access,
    ERenderResourceAccessBit dst_access,
    boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::ExecuteBufferBarrier,
        (cpuword)&buffer,
        (cpuword)src_stage,
        (cpuword)dst_stage,
        (cpuword)src_access,
        (cpuword)dst_access
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}

void triton::CRenderCommandProxy::ExecuteImageBarrier(
    const SGPUTextureResource& buffer,
    ERenderPipelineStageBit src_stage,
    ERenderPipelineStageBit dst_stage,
    ERenderResourceAccessBit src_access,
    ERenderResourceAccessBit dst_access,
    ERenderImageAspectBit aspect,
    ERenderImageLayout src_layout,
    ERenderImageLayout dst_layout,
    types::boolean waitForResult
)
{
    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::ExecuteImageBarrier,
        (cpuword)&buffer,
        (cpuword)src_stage,
        (cpuword)dst_stage,
        (cpuword)src_access,
        (cpuword)dst_access,
        (cpuword)aspect,
        (cpuword)src_layout,
        (cpuword)dst_layout
    ));

    if (waitForResult == True)
        _context->GetSubsystem<XEngine>()->
            GetSynchronization()->
            WaitForRenderCommandResult<void*>();
}