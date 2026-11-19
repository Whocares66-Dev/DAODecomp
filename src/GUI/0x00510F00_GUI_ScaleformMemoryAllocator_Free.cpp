// Candidate for 0x00510F00 GUI::ScaleformMemoryAllocator::Free. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
void operator_delete(void* p);
}

namespace GUI {
class ScaleformMemoryAllocator {
public:
    void Free(void* block);
};
}

// FUNCTION: 0x00510F00
void GUI::ScaleformMemoryAllocator::Free(void* block)
{
    ECMemory::operator_delete(block);
}
