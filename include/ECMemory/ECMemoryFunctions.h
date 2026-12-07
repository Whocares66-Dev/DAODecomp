#pragma once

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
