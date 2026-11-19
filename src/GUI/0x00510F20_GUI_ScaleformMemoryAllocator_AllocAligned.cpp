namespace ECMemory {
void* __cdecl AllocateSwapped(int poolId, unsigned int size);
}

namespace GUI {
class ScaleformMemoryAllocator {
public:
    void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra);
};
}

// FUNCTION: 0x00510F20
void* GUI::ScaleformMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra)
{
    return ECMemory::AllocateSwapped(align, size + extra);
}
