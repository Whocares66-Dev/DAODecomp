// Candidate for 0x004694C0 Renderer::EclipseUmbraServices::allocateMemory. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Renderer {
class EclipseUmbraServices {
public:
    void* allocateMemory(unsigned int size);
};
}

class ECMemory {
public:
    static void* Allocate(unsigned int size, int align);
};

// FUNCTION: 0x004694C0
void* Renderer::EclipseUmbraServices::allocateMemory(unsigned int size)
{
    return ECMemory::Allocate(size, 8);
}
