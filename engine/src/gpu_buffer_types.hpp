// gpu_buffer_types.hpp

#pragma once

#include "types.hpp"

namespace triton
{
	enum class EGPUBufferType : types::dword
	{
		Unknown,
		Vertex = 1,
		Index = 2,
		Uniform = 4,
		Storage = 8,
		Staging = 16,
		Indirect = 32
	};
}