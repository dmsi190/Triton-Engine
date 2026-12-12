// time.cpp

#include "time.hpp"

using namespace types;

triton::XTime::XTime(const SMemAlloc& mem_alloc, cContext* context) : XSubsystem(mem_alloc, context) {}

void triton::XTime::BeginFrame()
{
	_last_timepoint = std::chrono::steady_clock::now();
}

void triton::XTime::EndFrame()
{
	const auto current_timepoint = std::chrono::steady_clock::now();
	const auto elapsed = current_timepoint - _last_timepoint;

	_frame_time = elapsed.count();
}