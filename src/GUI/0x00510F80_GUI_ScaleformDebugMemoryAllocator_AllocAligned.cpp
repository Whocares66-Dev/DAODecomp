// Candidate for 0x00510F80 GUI::ScaleformDebugMemoryAllocator::AllocAligned. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void* AllocateSwapped(int poolId, unsigned int size);
}

namespace GUI {
class ScaleformDebugMemoryAllocator {
public:
    void* AllocAligned(unsigned int size, unsigned int align, unsigned int extra, int a4, int a5, int a6, int a7);
};
}

// FUNCTION: 0x00510F80
void* GUI::ScaleformDebugMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra, int a4, int a5, int a6, int a7)
{
    return ECMemory::AllocateSwapped(align, size);
}
