// staging_buffer_element.hpp

#pragma once

#include "gpu_buffer.hpp"

namespace triton
{
    class CStagingBufferElement
    {
    protected:
        XGPUBuffer*             _buffer;
        GPUBufferStagingIndex   _buffer_index;

    public:
        CStagingBufferElement(XGPUBuffer* buffer) : _buffer(buffer)
        {
            _buffer_index = _buffer->AcquireStagingIndex();
        }

        ~CStagingBufferElement()
        {
            _buffer->ReleaseStagingIndex(_buffer_index);
        }

        inline GPUBufferStagingIndex GetBufferIndex() const
        {
            return _buffer_index;
        }
    };
}