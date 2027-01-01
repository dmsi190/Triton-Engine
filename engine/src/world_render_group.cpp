// world_render_group.cpp

#include <cstring>
#include <cstddef>
#include "world_render_group.hpp"
#include "graphics_buffers.hpp"
#include "world_object.hpp"
#include "camera.hpp"

using namespace types;

triton::XRenderGroup::XRenderGroup(
	const SMemAlloc& mem_alloc,
	cContext* context,
	XCamera* camera,
	ERenderInstanceMotionType motion_type,
	const SGeometryView& shared_geometry,
	XMaterial* shared_material,
	types::usize max_instance_count
) :
	iObject(mem_alloc, context),
	CStagingBufferElement(CGraphicsBuffers::GetRenderGroupBuffer()),
	_motion_type(motion_type),
	_camera(camera),
	_shared_geometry(shared_geometry),
	_shared_material(shared_material),
	_max_instance_count(max_instance_count),
	_instance_count(0),
	_instance_buffer_start_offset(0)
{
	if (!_max_instance_count)
		return;

	if (_motion_type == ERenderInstanceMotionType::Static)
		_instance_buffer_frame =
			CGraphicsBuffers::GetStaticInstanceBuffer()->AcquireStagingFrame(_max_instance_count);
	else if (_motion_type == ERenderInstanceMotionType::Dynamic)
		_instance_buffer_frame =
			CGraphicsBuffers::GetDynamicInstanceBuffer()->AcquireStagingFrame(_max_instance_count);

	_instance_buffer_start_offset = _instance_buffer_frame.begin_index;

	const usize instances_buffer_byte_size = _max_instance_count * sizeof(SRenderInstance);

	_instances_memory = CMemoryAllocator::Allocate(instances_buffer_byte_size);
	_instances = (SRenderInstance*)_instances_memory.mem;

	std::memset(&_instances[0], 0, instances_buffer_byte_size);

	SRenderGroupGPULayout render_group_gpu_layout = {};
	render_group_gpu_layout.camera_index = _camera->GetBufferIndex();
	render_group_gpu_layout.motion_type = (dword)_motion_type;
	render_group_gpu_layout.geometry_draw_info = _shared_geometry.draw_info;
	render_group_gpu_layout.geometry_draw_info.instance_offset = _instance_buffer_start_offset;

	_buffer->WriteStaging(
		_buffer_index,
		0,
		&render_group_gpu_layout,
		sizeof(SRenderGroupGPULayout)
	);
}

triton::XRenderGroup::~XRenderGroup()
{
	CMemoryAllocator::Deallocate(_instances_memory);

	if (_motion_type == ERenderInstanceMotionType::Static)
		CGraphicsBuffers::GetStaticInstanceBuffer()->ReleaseStagingFrame(_instance_buffer_frame);
	else if (_motion_type == ERenderInstanceMotionType::Dynamic)
		CGraphicsBuffers::GetDynamicInstanceBuffer()->ReleaseStagingFrame(_instance_buffer_frame);
}

triton::SRenderInstance* triton::XRenderGroup::AddInstance(XWorldObject* connected_object)
{
	if (_instance_count >= _max_instance_count || !connected_object)
		return nullptr;

	SRenderInstance& new_instance = _instances[_instance_count];

	new_instance = SRenderInstance(
		_instance_buffer_start_offset + _instance_count,
		connected_object
	);

	_instance_count += 1;

	const u32 instance_count32 = _instance_count;

	_buffer->WriteStaging(
		_buffer_index,
		offsetof(SRenderGroupGPULayout, geometry_draw_info) + offsetof(SGeometryDrawInfo, instance_count),
		&instance_count32,
		sizeof(u32)
	);

	return &new_instance;
}

void triton::XRenderGroup::RemoveInstance(SRenderInstance* instance)
{
	if (!_instance_count || !instance)
		return;

	const u32 last_instance_buffer_index = _instance_buffer_start_offset + _instance_count - 1;

	if (instance->instance_buffer_index != last_instance_buffer_index)
	{
		const SRenderInstance& last_instance = _instances[_instance_count - 1];

		instance->connected_object = last_instance.connected_object;

		instance->SetMaterialIndex(
			instance->connected_object->GetMotionType(),
			instance->connected_object->GetMaterialIndex()
		);
		instance->SetWorldMatrix(
			instance->connected_object->GetMotionType(),
			instance->connected_object->GetWorldMatrix()
		);
	}

	_instance_count -= 1;

	const u32 instance_count32 = _instance_count;

	_buffer->WriteStaging(
		_buffer_index,
		offsetof(SRenderGroupGPULayout, geometry_draw_info) + offsetof(SGeometryDrawInfo, instance_count),
		&instance_count32,
		sizeof(u32)
	);
}