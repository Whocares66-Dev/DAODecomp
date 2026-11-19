// Candidate for 0x00469520 Renderer::EclipseToolsetUmbraServices::deallocateMemory. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

void __cdecl free(void* memblock);

namespace Umbra {
namespace LibraryDefs {
class Services {
public:
};
}
}

namespace Renderer {
class EclipseUmbraServices : public Umbra::LibraryDefs::Services {
public:
    virtual ~EclipseUmbraServices();
    virtual void error(char* message);
    virtual void* allocateMemory(unsigned int size);
    virtual void deallocateMemory(void* block);
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
};
}

namespace Renderer {
class EclipseToolsetUmbraServices : public Renderer::EclipseUmbraServices {
public:
    virtual void* allocateMemory(unsigned int size);
    virtual void deallocateMemory(void* block);
};
}

// FUNCTION: 0x00469520
void Renderer::EclipseToolsetUmbraServices::deallocateMemory(void* block)
{
    free(block);
}
