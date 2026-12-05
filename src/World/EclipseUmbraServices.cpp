#include "PCH/WorldPCH.h"
#include "Renderer/EclipseUmbraServices.h"
#include "Renderer/IUmbraRenderer.h"
#include "ECMemory/ECMemory.h"
#include "ECMemory/Pools.h"

extern "C" size_t mbstowcs(wchar_t *dest, const char *src, size_t count);

// From src/World/0x00469470_Renderer_EclipseUmbraServices_error.cpp
// FUNCTION: 0x00469470
void Renderer::EclipseUmbraServices::error(char *message)
{
    wchar_t buf[256];
    mbstowcs(buf, message, 0xff);
}

// From src/World/0x004694C0_Renderer_EclipseUmbraServices_allocateMemory.cpp
// FUNCTION: 0x004694C0
void *Renderer::EclipseUmbraServices::allocateMemory(unsigned int size)
{
    return ECMemory::Allocate(size, 8);
}

// From src/World/0x004694E0_Renderer_EclipseUmbraServices_deallocateMemory.cpp
// FUNCTION: 0x004694E0
void Renderer::EclipseUmbraServices::deallocateMemory(void *block)
{
    ECMemory::Free(block);
}

// Slots 4 and 5 are two-instruction forwarders to the renderer (the exe's stubs 0x004694F0 and 0x00469500).
// FUNCTION: 0x004694F0
bool Renderer::EclipseUmbraServices::vf10(unsigned int key)
{
    return renderer->CreateQuery(key);
}

// FUNCTION: 0x00469500
void Renderer::EclipseUmbraServices::vf14(unsigned int key)
{
    renderer->DestroyQuery(key);
}

Renderer::EclipseUmbraServices *CreateEclipseUmbraServices()
{
    return new Renderer::EclipseUmbraServices;
}
