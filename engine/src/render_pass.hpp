// render_pass.hpp

#pragma once

#include "object.hpp"
#include "render_pass_type_enum.hpp"
#include "types.hpp"

namespace triton
{
    class cContext;
    class XShader;

	class IRenderPass : public iObject
	{
        TRITON_OBJECT(IRenderPass)

    protected:
        ERenderPassType         _type;
        XShader*                _shader;
        
    public:
        explicit IRenderPass(
            const SMemAlloc& mem_alloc,
            cContext* context,
            ERenderPassType type,
            XShader* shader
        ) : iObject(mem_alloc, context), _type(type), _shader(shader) {}

        ~IRenderPass() override = default;

        virtual void Render() = 0;

        inline XShader* GetShader() { return _shader; }
	};
}