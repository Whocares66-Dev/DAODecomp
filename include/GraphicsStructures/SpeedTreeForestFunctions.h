#pragma once

// Free functions defined in SpeedTreeForest.cpp, declared here once for all users.
void * __stdcall FMODMemoryAllocCallback(unsigned int, unsigned int);

namespace SpeedTree
{
void SetLightDirection(const float *);
} // namespace SpeedTree

namespace SpeedTree
{
void SetAllocator();
} // namespace SpeedTree
