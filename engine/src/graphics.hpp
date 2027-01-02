// graphics.hpp

#pragma once

#include "subsystem.hpp"
#include "gpu_texture_resource.hpp"
#include "types.hpp"

namespace triton
{
    class XShader;
    class XRenderTarget;
    class XCamera;
    class XRenderPassChain;

	class XGraphics : public XSubsystem
	{
        TRITON_OBJECT(XGraphics)

        XShader*                    _culling_shader;
        XShader*                    _opaque_rigid_phong_shader;
        XShader*                    _opaque_rigid_pbr_shader;
        XRenderTarget*              _opaque_render_target;
        XCamera*                    _camera;
        XRenderPassChain*           _render_pass_chain;

	public:
        explicit XGraphics(const SMemAlloc& mem_alloc, cContext* context);

        ~XGraphics() override;

        void UpdateCamera();

        void FlushBuffers();

        void ExecutePasses();
        
        inline XCamera* GetCamera() const
        {
            return _camera;
        }

        inline XRenderPassChain* GetRenderPassChain() const
        {
            return _render_pass_chain;
        }

    private:
        void CreateShaders();

        const SGPUTextureResource& CreateRenderTargets();

        void CreateCamera();

        void CreateRenderPassChain();

        void DestroyShaders();

        void DestroyRenderTargets();

        void DestroyCamera();

        void DestroyRenderPassChain();

        void ReleaseSwapchainResources();
	};
}