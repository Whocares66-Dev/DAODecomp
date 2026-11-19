// Candidate for 0x00510F40 GUI::ScaleformDebugMemoryAllocator::Free. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace ECMemory {
    void operator_delete(void* p);
}

namespace GUI {
class ScaleformDebugMemoryAllocator {
public:
    void Free(void* p, int a2, int a3, int a4, int a5);
};
}

// FUNCTION: 0x00510F40
void GUI::ScaleformDebugMemoryAllocator::Free(void* p, int a2, int a3, int a4, int a5)
{
    ECMemory::operator_delete(p);
}
