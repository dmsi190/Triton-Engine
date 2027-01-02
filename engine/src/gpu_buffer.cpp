// gpu_buffer.cpp

#include <cstdlib>
#include <cstring>
#include "gpu_buffer.hpp"
#include "render_command_proxy.hpp"
#include "context.hpp"
#include "engine.hpp"
#include "application.hpp"

using namespace types;

triton::XGPUBuffer::XGPUBuffer(
    const SMemAlloc& mem_alloc,
    cContext* context,
    EGPUBufferType type,
    usize element_byte_size,
    usize byte_size,
    s32 slot
) : iObject(mem_alloc, context),
    _element_byte_size(element_byte_size),
    _element_count(byte_size / _element_byte_size),
    _reserve_capacity(
        _context->GetSubsystem<XEngine>()->
        GetApplication()->
        GetCapabilities().staging_buffer_reserve_capacity
    ),
    _staging_buffer(nullptr),
    _staging_element_count(0),
    _occupancy_buffer(nullptr),
    _dirty_bit(False),
    _slot(slot)
{
    _gpu_buffer = CRenderCommandProxy::CreateBuffer(type, byte_size, True);

    ResizeBuffers(_reserve_capacity);
}

triton::XGPUBuffer::~XGPUBuffer()
{
    if (_staging_buffer)
        std::free(_staging_buffer);

    CRenderCommandProxy::DestroyBuffer(_gpu_buffer, True);
}

void triton::XGPUBuffer::Write(types::usize offset, const types::u8* data, types::usize byte_size)
{
    CRenderCommandProxy::WriteBuffer(_gpu_buffer, offset, data, byte_size);
}

void triton::XGPUBuffer::WriteImmediate(usize offset, const u8* data, usize byte_size)
{
    CRenderCommandProxy::WriteBufferImmediate(_gpu_buffer, offset, data, byte_size, True);
}

triton::GPUBufferStagingIndex triton::XGPUBuffer::AcquireStagingIndex()
{
    for (usize i = 0; i < _staging_element_count; ++i)
    {
        if (_occupancy_buffer[i] == 0)
        {
            _occupancy_buffer[i] = 1;

            return (GPUBufferStagingIndex)i;
        }
    }

    const usize old_staging_element_count = _staging_element_count;

    ResizeBuffers(old_staging_element_count + _reserve_capacity);

    _occupancy_buffer[old_staging_element_count] = 1;

    return (GPUBufferStagingIndex)old_staging_element_count;
}

triton::SGPUBufferFrame triton::XGPUBuffer::AcquireStagingFrame(usize count)
{
    if (!count)
        return {};

    usize begin_index;

    for (begin_index = 0; begin_index < _staging_element_count; ++begin_index)
    {
        boolean is_free = True;

        usize check_count = 0;

        for (usize j = begin_index; j < _staging_element_count; ++j)
        {
            if (_occupancy_buffer[j] == 1)
            {
                is_free = False;
                break;
            }

            ++check_count;
            
            if (check_count == count)
                break;
        }

        if (is_free == True)
        {
            if (check_count == count)
            {
                std::memset(&_occupancy_buffer[begin_index], 1, count);

                SGPUBufferFrame frame;
                frame.begin_index = (GPUBufferStagingIndex)begin_index;
                frame.count = count;

                return frame;
            }
            else
            {
                break;
            }
        }
    }

    ResizeBuffers(begin_index + count + _reserve_capacity);

    std::memset(&_occupancy_buffer[begin_index], 1, count);

    SGPUBufferFrame frame;
    frame.begin_index = (GPUBufferStagingIndex)begin_index;
    frame.count = count;

    return frame;
}

void triton::XGPUBuffer::ReleaseStagingIndex(GPUBufferStagingIndex index)
{
    const usize int_index = (usize)index;

    _occupancy_buffer[int_index] = 0;

    usize cut_count = 0;
    
    for (usize i = _staging_element_count; i > 0; --i)
    {
        if (_occupancy_buffer[i - 1] == 0)
            break;

        ++cut_count;
    }

    if (cut_count >= _reserve_capacity)
        ResizeBuffers(_staging_element_count - cut_count);
}

void triton::XGPUBuffer::ReleaseStagingFrame(const SGPUBufferFrame& frame)
{
    const usize int_begin_index = (usize)frame.begin_index;

    std::memset(&_occupancy_buffer[int_begin_index], 0, frame.count);

    usize cut_count = 0;

    for (usize i = _staging_element_count; i > 0; --i)
    {
        if (_occupancy_buffer[i - 1] == 0)
            break;

        ++cut_count;
    }

    if (cut_count >= _reserve_capacity)
        ResizeBuffers(_staging_element_count - cut_count);
}

void triton::XGPUBuffer::WriteStaging(
    GPUBufferStagingIndex index,
    usize element_local_byte_offset,
    const void* data,
    usize byte_size
)
{
    const usize int_index = (usize)index;

    void* element_ptr = (u8*)_staging_buffer + int_index * _element_byte_size;

    void* write_ptr = (u8*)element_ptr + element_local_byte_offset;

    std::memcpy(write_ptr, data, byte_size);

    _dirty_bit = True;
}

void triton::XGPUBuffer::Flush()
{
    if (_dirty_bit == True)
        WriteImmediate(0, (const u8*)_staging_buffer, _staging_element_count * _element_byte_size);

    _dirty_bit = False;
}

void triton::XGPUBuffer::ResizeBuffers(usize new_size)
{
    if (new_size == _staging_element_count)
        return;

    const usize prev_staging_element_count = _staging_element_count;

    _staging_element_count = new_size;

    const usize new_staging_buffer_byte_size = _staging_element_count * _element_byte_size;

    if (!_staging_buffer)
        _staging_buffer = std::malloc(new_staging_buffer_byte_size);
    else
        _staging_buffer = std::realloc(_staging_buffer, new_staging_buffer_byte_size);

    const usize new_occupancy_buffer_byte_size = _staging_element_count * sizeof(u8);

    if (!_occupancy_buffer)
        _occupancy_buffer = (u8*)std::malloc(new_occupancy_buffer_byte_size);
    else
        _occupancy_buffer = (u8*)std::realloc(_occupancy_buffer, new_occupancy_buffer_byte_size);

    if (_staging_element_count > prev_staging_element_count)
        std::memset(
            &_occupancy_buffer[prev_staging_element_count],
            0,
            _staging_element_count - prev_staging_element_count
        );
}