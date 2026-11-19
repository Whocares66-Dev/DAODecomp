// Candidate for 0x00469510 Renderer::EclipseToolsetUmbraServices::allocateMemory.

void* __cdecl malloc(unsigned int size);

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

// FUNCTION: 0x00469510
void* Renderer::EclipseToolsetUmbraServices::allocateMemory(unsigned int size)
{
    return malloc(size);
}
