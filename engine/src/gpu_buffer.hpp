// gpu_buffer.hpp

#pragma once

#include "object.hpp"
#include "gpu_buffer_resource.hpp"

namespace triton
{
	class cContext;

	using GPUBufferStagingIndex = types::u32;

	struct SGPUBufferFrame
	{
		GPUBufferStagingIndex begin_index;
		types::usize count;
	};

	class XGPUBuffer : public iObject
	{
		TRITON_OBJECT(XGPUBuffer)

		types::usize		_element_byte_size;
		types::usize		_element_count;
		types::usize		_reserve_capacity;
		SGPUBufferResource	_gpu_buffer = SGPUBufferResource::Invalid();
		types::usize		_staging_element_count;
		void*				_staging_buffer;
		types::u8*			_occupancy_buffer;
		types::boolean		_dirty_bit;
		types::u32			_slot;

	public:
		explicit XGPUBuffer(
			const SMemAlloc& mem_alloc,
			cContext* context,
			EGPUBufferType type,
			types::usize element_byte_size,
			types::usize byte_size,
			types::s32 slot
		);

		~XGPUBuffer() override;

		void Write(types::usize offset, const types::u8* data, types::usize byte_size);

		void WriteImmediate(types::usize offset, const types::u8* data, types::usize byte_size);

		GPUBufferStagingIndex AcquireStagingIndex();

		SGPUBufferFrame AcquireStagingFrame(types::usize count);

		void ReleaseStagingIndex(GPUBufferStagingIndex index);

		void ReleaseStagingFrame(const SGPUBufferFrame& frame);

		void WriteStaging(
			GPUBufferStagingIndex index,
			types::usize element_local_byte_offset,
			const void* data,
			types::usize byte_size
		);

		void Flush();

		inline const SGPUBufferResource& GetGPUResource() const { return _gpu_buffer; }

		inline types::usize GetSlot() const { return _slot; }

	private:
		void ResizeBuffers(types::usize new_size);
	};
}