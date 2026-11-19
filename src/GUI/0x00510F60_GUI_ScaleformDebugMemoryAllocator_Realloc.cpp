// Candidate for 0x00510F60 GUI::ScaleformDebugMemoryAllocator::Realloc. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void* ReallocateOrAllocate(void* ptr, unsigned int size);
}

namespace GUI {
class ScaleformDebugMemoryAllocator {
public:
    void* Realloc(void* p, unsigned int size, int a3, int a4, int a5, int a6);
};
}

// FUNCTION: 0x00510F60
void* GUI::ScaleformDebugMemoryAllocator::Realloc(void* p, unsigned int size, int a3, int a4, int a5, int a6)
{
    return ECMemory::ReallocateOrAllocate(p, size);
}
