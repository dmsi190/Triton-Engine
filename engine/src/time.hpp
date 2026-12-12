// time.hpp

#pragma once

#include <chrono>
#include <string>
#include <typeinfo>
#include "log.hpp"
#include "subsystem.hpp"
#include "types.hpp"

namespace triton
{
	class cContext;

	class XTime : public XSubsystem
	{
		TRITON_OBJECT(XTime)

		std::chrono::steady_clock::time_point _last_timepoint;
		types::f32 _frame_time = 0.0f;

	public:
		explicit XTime(const SMemAlloc& mem_alloc, cContext* context);

		~XTime() override = default;

		void BeginFrame();

		void EndFrame();

		inline types::f32 GetFrameTime() const { return _frame_time; }
	};
}