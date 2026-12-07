#pragma once

// Free functions defined in IPlatform.cpp, declared here once for all users.
namespace ECMemory
{
void * AllocateSwapped(int, unsigned int);
} // namespace ECMemory

namespace ECMemory
{
void * ReallocateOrAllocate(void *, unsigned int);
} // namespace ECMemory
