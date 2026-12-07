#pragma once

// ECMemory, the engine allocator namespace (pools: 0x004B8xxx..0x004B93xx).
namespace ECMemory
{
void __cdecl Free(void *p); // 0x004B9080
}

// Free functions defined in ECMemory.cpp, declared here once for all users.
namespace ECMemory
{
unsigned int GetCurrentPoolId();
} // namespace ECMemory

namespace ECMemory
{
void Free(void *);
} // namespace ECMemory

namespace ECMemory
{
void PushPoolId(unsigned int);
} // namespace ECMemory

namespace ECMemory
{
void PopPoolId(unsigned int);
} // namespace ECMemory
