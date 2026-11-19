// Candidate for 0x004694E0 Renderer::EclipseUmbraServices::deallocateMemory. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class EclipseUmbraServices {
public:
    void deallocateMemory(void* block);
};
}

class ECMemory {
public:
    static void Free(void* block);
};

// FUNCTION: 0x004694E0
void Renderer::EclipseUmbraServices::deallocateMemory(void* block)
{
    ECMemory::Free(block);
}
