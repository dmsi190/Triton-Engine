// render_target.cpp

#include <functional>
#include "render_target.hpp"
#include "thread_guard.hpp"
#include "context.hpp"
#include "engine.hpp"
#include "synchronization.hpp"
#include "render_command_proxy.hpp"

using namespace types;

triton::XRenderTarget::XRenderTarget(
    const SMemAlloc& mem_alloc,
    cContext* context,
    const std::vector<XTexture*>& colorAttachments,
    XTexture* depthAttachment
) : iObject(mem_alloc, context),
    _colorAttachments(colorAttachments),
    _depthAttachment(depthAttachment)
{
    CThreadGuard::AssertMain();

    std::vector<std::reference_wrapper<SGPUTextureResource>>* gpu_color_attachments =
        new std::vector<std::reference_wrapper<SGPUTextureResource>>();

    for (usize i = 0; i < colorAttachments.size(); i++)
        gpu_color_attachments->push_back(
            (SGPUTextureResource&)colorAttachments[i]->GetGPUResource()
        );

    const SGPUTextureResource& gpu_depth_attachment = depthAttachment->GetGPUResource();

    _gpuRenderTarget = CRenderCommandProxy::CreateRenderTarget(
        *gpu_color_attachments,
        gpu_depth_attachment,
        True
    );

    delete gpu_color_attachments;
}

triton::XRenderTarget::~XRenderTarget()
{
    CThreadGuard::AssertMain();

    CRenderCommandProxy::DestroyRenderTarget(_gpuRenderTarget, True);
}