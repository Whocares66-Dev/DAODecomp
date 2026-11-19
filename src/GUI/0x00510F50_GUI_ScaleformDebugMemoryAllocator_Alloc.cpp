// Candidate for 0x00510F50 GUI::ScaleformDebugMemoryAllocator::Alloc. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void* operator_new(unsigned int size);
}

namespace GUI {
class ScaleformDebugMemoryAllocator {
public:
    void* Alloc(unsigned int size, int a2, int a3, int a4, int a5);
};
}

// FUNCTION: 0x00510F50
void* GUI::ScaleformDebugMemoryAllocator::Alloc(unsigned int size, int a2, int a3, int a4, int a5)
{
    return ECMemory::operator_new(size);
}
