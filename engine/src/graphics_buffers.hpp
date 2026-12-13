// graphics_buffers.hpp

#pragma once

#include "object.hpp"
#include "gpu_buffer_resource.hpp"

namespace triton
{
	class cContext;
	class XGPUBuffer;

	class CGraphicsBuffers final
	{
		inline static cContext*			_context;
		inline static XGPUBuffer*		_rigid_vertex_buffer;
		inline static XGPUBuffer*		_skinned_vertex_buffer;
		inline static XGPUBuffer*		_rigid_index_buffer;
		inline static XGPUBuffer*		_skinned_index_buffer;
		inline static XGPUBuffer*		_static_instance_buffer;
		inline static XGPUBuffer*		_dynamic_instance_buffer;
		inline static XGPUBuffer*		_material_buffer;
		inline static XGPUBuffer*		_skinned_bone_buffer;
		inline static XGPUBuffer*		_camera_buffer;
		inline static XGPUBuffer*		_render_group_buffer;
		inline static XGPUBuffer*		_draw_commands_main_buffer;
		inline static XGPUBuffer*		_draw_commands_shadow_buffer;
		inline static XGPUBuffer*		_render_groups_to_cull_main_buffer;
		inline static XGPUBuffer*		_render_groups_to_cull_shadow_buffer;
		inline static XGPUBuffer*		_visible_static_instance_buffer;
		inline static XGPUBuffer*		_visible_dynamic_instance_buffer;

	public:
		static void Initialize(cContext* context);

		static void Release();

		static XGPUBuffer* GetRigidVertexBuffer() { return _rigid_vertex_buffer; }

		static XGPUBuffer* GetSkinnedVertexBuffer() { return _skinned_vertex_buffer; }

		static XGPUBuffer* GetRigidIndexBuffer() { return _rigid_index_buffer; }

		static XGPUBuffer* GetSkinnedIndexBuffer() { return _skinned_index_buffer; }

		static XGPUBuffer* GetStaticInstanceBuffer() { return _static_instance_buffer; }

		static XGPUBuffer* GetDynamicInstanceBuffer() { return _dynamic_instance_buffer; }

		static XGPUBuffer* GetMaterialBuffer() { return _material_buffer; }

		static XGPUBuffer* GetSkinnedBoneBuffer() { return _skinned_bone_buffer; }

		static XGPUBuffer* GetCameraBuffer() { return _camera_buffer; }

		static XGPUBuffer* GetRenderGroupBuffer() { return _render_group_buffer; }

		static XGPUBuffer* GetDrawCommandsMainBuffer() { return _draw_commands_main_buffer; }

		static XGPUBuffer* GetDrawCommandsShadowBuffer() { return _draw_commands_shadow_buffer; }

		static XGPUBuffer* GetRenderGroupsToCullMainBuffer() { return _render_groups_to_cull_main_buffer; }

		static XGPUBuffer* GetRenderGroupsToCullShadowBuffer() { return _render_groups_to_cull_shadow_buffer; }

		static XGPUBuffer* GetVisibleStaticInstanceBuffer() { return _visible_static_instance_buffer; }

		static XGPUBuffer* GetVisibleDynamicInstanceBuffer() { return _visible_dynamic_instance_buffer; }
	};
}