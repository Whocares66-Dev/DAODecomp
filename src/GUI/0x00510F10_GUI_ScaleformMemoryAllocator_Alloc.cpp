// Candidate for 0x00510F10 GUI::ScaleformMemoryAllocator::Alloc. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
void* operator_new(unsigned int size);
}

namespace GUI {
class ScaleformMemoryAllocator {
public:
    void* Alloc(unsigned int size);
};
}

// FUNCTION: 0x00510F10
void* GUI::ScaleformMemoryAllocator::Alloc(unsigned int size)
{
    return ECMemory::operator_new(size);
}
