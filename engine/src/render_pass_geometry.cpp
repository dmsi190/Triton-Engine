// render_pass_geometry.cpp

#include "render_pass_geometry.hpp"
#include "thread_guard.hpp"
#include "render_binding_group_binding_struct.hpp"
#include "shader_stage_bit_enum.hpp"
#include "input_backend.hpp"
#include "geometry_storage.hpp"
#include "gpu_buffer.hpp"
#include "graphics.hpp"
#include "render_pass_culling.hpp"
#include "graphics_buffers.hpp"
#include "render_command_proxy.hpp"
#include "creator.hpp"
#include "synchronization.hpp"
#include "world_render_group.hpp"

using namespace types;

triton::XRenderPassGeometry::XRenderPassGeometry(
    const SMemAlloc& mem_alloc,
    cContext* context,
    XRenderTarget* render_target,
    boolean bClearRenderTarget,
    const cVector4& clearColor,
    f32 clearDepth,
    const std::vector<ERenderResourceUsage>& srcAttachmentsUsage,
    const std::vector<ERenderResourceUsage>& dstAttachmentsUsage,
    XShader* shader,
    ERenderPrimitiveTopology primitiveTopology,
    const SViewport& viewport
) :
    IRenderPass(mem_alloc, context, ERenderPassDispatch::Geometry, shader),
    _bClearRenderTarget(bClearRenderTarget),
    _renderTarget(render_target),
    _primitiveTopology(primitiveTopology),
    _viewport(viewport)
{
    const SGPURenderTargetResource& render_target_resource = render_target->GetGPUResource();

    _gpu_render_pass = CRenderCommandProxy::CreateRenderPass(
        render_target_resource,
        bClearRenderTarget,
        clearColor,
        clearDepth,
        srcAttachmentsUsage,
        dstAttachmentsUsage,
        True
    );    

    std::vector<SRenderBindingGroupBinding>* buffer_binding_group_bindings =
        new std::vector<SRenderBindingGroupBinding>();

    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetMaterialBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetMaterialBuffer()->GetGPUResource()
        )
    );
    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetSkinnedBoneBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetSkinnedBoneBuffer()->GetGPUResource()
        )
    );
    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetVisibleStaticInstanceBuffer()->GetGPUResource()
        )
    );
    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetVisibleDynamicInstanceBuffer()->GetGPUResource()
        )
    );
    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetStaticInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetStaticInstanceBuffer()->GetGPUResource()
        )
    );
    buffer_binding_group_bindings->push_back(
        SRenderBindingGroupBinding(
            CGraphicsBuffers::GetDynamicInstanceBuffer()->GetSlot(),
            ERenderBindingGroupBindingType::StorageBuffer,
            EShaderStageBit::Vertex,
            (SGPUResource*)&CGraphicsBuffers::GetDynamicInstanceBuffer()->GetGPUResource()
        )
    );

    _gpuBindingGroupLayouts.push_back(
        CRenderCommandProxy::CreateBindingGroupLayout(
            *buffer_binding_group_bindings,
            True
        )
    );

    std::vector<SRenderBindingGroupBinding>* texture_binding_group_bindings =
        new std::vector<SRenderBindingGroupBinding>();

    for (usize i = 0; i < 4; ++i)
        texture_binding_group_bindings->push_back(
            SRenderBindingGroupBinding(
                i,
                ERenderBindingGroupBindingType::TextureSampler,
                EShaderStageBit::Pixel,
                nullptr
            )
        );

    _gpuBindingGroupLayouts.push_back(
        CRenderCommandProxy::CreateBindingGroupLayout(
            *texture_binding_group_bindings,
            True
        )
    );

    _gpuBindingGroupBuffersArrays[0].push_back(
        CRenderCommandProxy::CreateBindingGroup(
            0,
            _gpuBindingGroupLayouts[0],
            *buffer_binding_group_bindings,
            *texture_binding_group_bindings,
            True
        )
    );

    _gpuBindingGroupBuffersArrays[1].push_back(
        _gpuBindingGroupBuffersArrays[0][0]
    );

    delete buffer_binding_group_bindings;
    delete texture_binding_group_bindings;

    _gpuPipeline = CRenderCommandProxy::CreatePipeline(
        _shader->GetGPUResource(),
        _gpuBindingGroupLayouts,
        True,
        _viewport,
        (SGPURenderTargetResource&)render_target_resource,
        _gpu_render_pass,
        primitiveTopology,
        EVertexBufferFormat::Rigid,
        True
    );
}

triton::XRenderPassGeometry::~XRenderPassGeometry()
{
    CRenderCommandProxy::DestroyPipeline(_gpuPipeline, True);

    for (auto& gpuBindingGroupLayout : _gpuBindingGroupLayouts)
        CRenderCommandProxy::DestroyBindingGroupLayout(gpuBindingGroupLayout, True);

    CRenderCommandProxy::DestroyRenderPass(_gpu_render_pass, True);
}

void triton::XRenderPassGeometry::UpdateRenderGroups(const std::vector<XRenderGroup*>& render_groups_to_draw)
{
    _render_groups = render_groups_to_draw;
}

void triton::XRenderPassGeometry::Render()
{
    Bind();
    Draw();
    Unbind();
}

void triton::XRenderPassGeometry::Bind()
{
    // TODO: [Vulkan backend] This must be done using render command queue on main thread
    // ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    // VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
    /*IGraphicsBackend* gfxBackend = _context->GetBackend<IGraphicsBackend>();

    XShader& shader = *_context->GetPool<CShaderPool>()->Get(_shader);
    gfxBackend->BindShader(shader.GetGPUResource());

    gfxBackend->SetViewport(_viewport);
    gfxBackend->BindDepthState(_depthState);
    gfxBackend->BindBlendState(_blendState);

    for (auto& tex : _inputTextures)
        gfxBackend->BindTextureNamed(shader.GetGPUResource(), tex.texture, tex.name, -1);

    auto iaResult = _context->GetPool<CInputLayoutPool>()->Get(_inputLayout);
    if (iaResult)
        gfxBackend->BindInputLayout((*iaResult).get().GetGPUResource());

    auto rtResult = _context->GetPool<CRenderTargetPool>()->Get(_renderTarget);
    if (rtResult)
        gfxBackend->BindRenderTarget((*rtResult).get().GetGPUResource());
    else
        gfxBackend->UnbindRenderTarget();

    if (_clearState.has_value())
    {
        SClearState cs = *_clearState;
        gfxBackend->ClearColor(cs.color);
        gfxBackend->ClearDepth(cs.depth);
    }*/
}

void triton::XRenderPassGeometry::Draw()
{
    // TODO: [Vulkan backend] This must be done using render command queue on main thread
    // ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    // VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
    /*IGraphicsBackend* gfxBackend = _context->GetBackend<IGraphicsBackend>();

    auto cameraResult = _context->GetPool<CCameraPool>()->Get(_camera);
    if (!cameraResult.has_value())
        return;

    XCamera& camera = *cameraResult;
    XShader& shader = *_context->GetPool<CShaderPool>()->Get(_shader);

    // TODO: remove this line
    const cVector2 mouseDelta = _context->GetBackend<IInputBackend>()->GetMouseDelta();
    camera.Update(mouseDelta, 800, 600, 65.0f, 0.01f, 10000.0f, 0.1f);
    cVector4 cameraWorldPos = cVector4(camera._worldPosition.GetX(), camera._worldPosition.GetY(), camera._worldPosition.GetZ(), 0.0f);
    ///////////////////////////////////////////////////////////////////////////

    camera.Bind(this);

    static u32 time = 0;
    time += 1;

    gfxBackend->SetShaderUniform(shader.GetGPUResource(), "time", (u32)time);
    gfxBackend->SetShaderUniform(shader.GetGPUResource(), "cameraPositionWorldSpace", 1, (f32*)&cameraWorldPos);

    for (usize i = 0; i < _renderInstancePacks.size(); i++)
    {
        XRenderInstancePack& instancePack =
            *_context->
            GetPool<CRenderInstancePackPool>()->
            Get(_renderInstancePacks.at(i));

        const SGeometryView sharedGeometry = instancePack.GetSharedGeometry();

        gfxBackend->SetShaderUniform(shader.GetGPUResource(), "instanceBatchType", (u32)instancePack.GetMotionType());
        gfxBackend->SetShaderUniform(shader.GetGPUResource(), "instanceOffset", (u32)instancePack.GetBufferOffset());
        
        const XMaterial::THandle& sharedMaterialHandle = instancePack.GetSharedMaterial();
        const XMaterial& sharedMaterial = *_context->GetPool<CMaterialPool>()->Get(sharedMaterialHandle);
        
        if (_shadingModel == EShadingModel::PBR)
        {
            const XTexture& sharedMaterialDiffuseTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetDiffuseTexture());
            const XTexture& sharedMaterialNormalTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetNormalTexture());
            const XTexture& sharedMaterialRoughnessTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetRoughnessTexture());
            const XTexture& sharedMaterialMetallicTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetMetallicTexture());

            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialDiffuseTex.GetGPUResource(),
                "inDiffuseTexture",
                0
            );
            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialNormalTex.GetGPUResource(),
                "inNormalTexture",
                1
            );
            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialRoughnessTex.GetGPUResource(),
                "inRoughnessTexture",
                2
            );
            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialMetallicTex.GetGPUResource(),
                "inMetallicTexture",
                3
            );
        }
        else if (_shadingModel == EShadingModel::PBR)
        {
            const XTexture& sharedMaterialDiffuseTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetDiffuseTexture());
            const XTexture& sharedMaterialNormalTex = *_context->GetPool<PTexturePool>()->Get(sharedMaterial.GetNormalTexture());

            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialDiffuseTex.GetGPUResource(),
                "inDiffuseTexture",
                0
            );
            gfxBackend->BindTextureNamed(
                shader.GetGPUResource(),
                sharedMaterialNormalTex.GetGPUResource(),
                "inNormalTexture",
                1
            );
        }

        gfxBackend->Draw(
            sharedGeometry._indexCount,
            sharedGeometry._vertexElementOffset,
            sharedGeometry._indexElementOffset,
            instancePack.GetInstanceCount()
        );
    }*/

    XCamera* camera = _context->GetSubsystem<XGraphics>()->GetCamera();
    
    XGPUBuffer* vertex_buffer = CGraphicsBuffers::GetRigidVertexBuffer();
    XGPUBuffer* index_buffer = CGraphicsBuffers::GetRigidIndexBuffer();

    const usize mainThreadWriteIndex = _context->GetSubsystem<XEngine>()->GetSynchronization()->GetWriteIndex();

    static f32 t = 0.0f;
    t += 1.0f;

    _pushConstantArrays[mainThreadWriteIndex].cameraViewProjectionMatrix = camera->GetViewProjectionMatrix();
    _pushConstantArrays[mainThreadWriteIndex].cameraWorldPosition = camera->GetWorldPosition();
    _pushConstantArrays[mainThreadWriteIndex].time = t;

    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::BeginRenderPass,
        (cpuword)&_gpu_render_pass,
        (cpuword)&_renderTarget->GetGPUResource(),
        (cpuword)&_gpuPipeline,
        (cpuword)&vertex_buffer->GetGPUResource(),
        (cpuword)&index_buffer->GetGPUResource(),
        (cpuword)&_gpuBindingGroupBuffersArrays[mainThreadWriteIndex]
    ));

    for (usize i = 0; i < _render_groups.size(); i++)
    {
        XRenderGroup* render_group = _render_groups.at(i);

        XMaterial* shared_material = render_group->GetSharedMaterial();

        const SGeometryView& sharedGeometry = render_group->GetSharedGeometry();

        _pushConstantArrays[mainThreadWriteIndex].instanceMotionType = (dword)render_group->GetMotionType();

        _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
            ERenderCommand::ExecuteRenderPass,
            (cpuword)1,
            (cpuword)&shared_material->GetBindingGroup(),
            (cpuword)&_gpuPipeline,
            (cpuword)&_pushConstantArrays[mainThreadWriteIndex],
            (cpuword)render_group->GetMotionType(),
            (cpuword)sharedGeometry.vertex_count,
            (cpuword)sharedGeometry.draw_info.index_count,
            (cpuword)render_group->GetInstanceCount(),
            (cpuword)sharedGeometry.draw_info.index_element_offset,
            (cpuword)sharedGeometry.draw_info.vertex_element_offset,
            (cpuword)render_group->GetInstanceBufferStartOffset()
        ));
    }

    _context->GetSubsystem<XEngine>()->GetRenderCommandRecorder()->PushCommand(SRenderCommand(
        ERenderCommand::EndRenderPass
    ));
}

void triton::XRenderPassGeometry::Unbind()
{
    // TODO: [Vulkan backend] This must be done using render command queue on main thread
    // ||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||||
    // VVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVVV
    /*IGraphicsBackend* gfxBackend = _context->GetBackend<IGraphicsBackend>();

    gfxBackend->UnbindInputLayout();

    for (auto& tex : _inputTextures)
        gfxBackend->UnbindTexture(tex.texture);

    gfxBackend->UnbindRenderTarget();*/
}