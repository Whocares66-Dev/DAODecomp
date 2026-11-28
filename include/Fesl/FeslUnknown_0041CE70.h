#pragma once

namespace Fesl
{
// The container allocator is constructed from a debug name at 0x00443809.
// No state is written by the constructor. Allocation and release take their
// size directly, including at the root cleanup in 0x004422B0.
class FeslUnknown_0041CE70
{
  public:
    explicit FeslUnknown_0041CE70(const char *name); // 0x0041CE70
    void *Allocate(unsigned bytes, int flags);       // 0x0041CE80
    void Free(void *memory, unsigned bytes);         // 0x0041CEC0
};
} // namespace Fesl
