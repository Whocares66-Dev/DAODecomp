#pragma once

namespace Umbra {
namespace LibraryDefs {
class Services {
public:
    virtual ~Services();

};
}
}

namespace Renderer {
class EclipseUmbraServices : public Umbra::LibraryDefs::Services {
public:
    void* renderer;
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
    virtual void* allocateMemory(unsigned int size);  // override slot 2, matched, 0x00469510
    virtual void deallocateMemory(void* block);  // override slot 3, matched, 0x00469520
};
}

