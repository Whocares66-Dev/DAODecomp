#include "../../include/Renderer/EclipseUmbraServices.h"

size_t mbstowcs(wchar_t* dest, const char* src, size_t count);

class ECMemory {
public:
    static void* Allocate(unsigned int size, int align);
static void Free(void* block);
};

// From src/World/0x00469470_Renderer_EclipseUmbraServices_error.cpp
// FUNCTION: 0x00469470
void Renderer::EclipseUmbraServices::error(char* message)
{
    wchar_t buf[256];
    mbstowcs(buf, message, 0xff);
}

// From src/World/0x004694C0_Renderer_EclipseUmbraServices_allocateMemory.cpp
// FUNCTION: 0x004694C0
void* Renderer::EclipseUmbraServices::allocateMemory(unsigned int size)
{
    return ECMemory::Allocate(size, 8);
}

// From src/World/0x004694E0_Renderer_EclipseUmbraServices_deallocateMemory.cpp
// FUNCTION: 0x004694E0
void Renderer::EclipseUmbraServices::deallocateMemory(void* block)
{
    ECMemory::Free(block);
}

Renderer::EclipseUmbraServices* CreateEclipseUmbraServices() { return new Renderer::EclipseUmbraServices; }
