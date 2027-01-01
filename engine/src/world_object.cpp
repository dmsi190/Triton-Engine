// world_object.cpp

#include <cstddef>
#include "world_object.hpp"
#include "graphics_buffers.hpp"

using namespace types;

triton::XWorldObject::XWorldObject(
	const SMemAlloc& mem_alloc,
	cContext* context,
	XRenderGroup* render_group,
	const cVector3& world_position
) : iObject(mem_alloc, context),
	_render_group(render_group)
{
	_render_instance = _render_group->AddInstance(this);

	_motion_type = _render_group->GetMotionType();

	XGPUBuffer* instance_buffer = nullptr;

	if (_motion_type == ERenderInstanceMotionType::Static)
		instance_buffer = CGraphicsBuffers::GetStaticInstanceBuffer();
	else if (_motion_type == ERenderInstanceMotionType::Dynamic)
		instance_buffer = CGraphicsBuffers::GetDynamicInstanceBuffer();

	SetWorldPosition(world_position);
}

triton::XWorldObject::~XWorldObject()
{
	_render_group->RemoveInstance(_render_instance);
}

void triton::XWorldObject::SetMaterial(XMaterial* material)
{
	_material = material;

	_render_instance->SetMaterialIndex(
		_motion_type,
		_material->GetBufferIndex()
	);
}

void triton::XWorldObject::SetWorldPosition(const cVector3& world_position)
{
	_transform.SetPosition(world_position);
	_transform.Transform();

	_render_instance->SetWorldMatrix(
		_motion_type,
		_transform.GetWorld()
	);
}

void triton::XWorldObject::SetScale(const cVector3& scale)
{
	_transform.SetScale(scale);
	_transform.Transform();

	_render_instance->SetWorldMatrix(
		_motion_type,
		_transform.GetWorld()
	);
}

void triton::XWorldObject::SetBoundingRadius(f32 radius)
{
	_render_instance->SetBoundingRadius(
		_motion_type,
		radius
	);
}

void triton::XWorldObject::PlayAnimation(usize index)
{
	//XAnimation& animation = *_context->GetPool<CAnimationPool>()->Get(_animations[index]);
	//XSkin& skin = *_context->GetPool<CSkinPool>()->Get(_skin);

	//static f32 time = 0.0f;

	//SAnimationFrame frame = *animation.EvaluateFrame(_skeleton, time);
	//skin.Skin(frame);

	//time += 0.1f;
}