#include "Renderer/EclipseToolsetUmbraServices.h"

extern "C" void *__cdecl malloc(unsigned int size);

extern "C" void __cdecl free(void *memblock);

// From
// src/Tools/0x00469510_Renderer_EclipseToolsetUmbraServices_allocateMemory.cpp
// FUNCTION: 0x00469510
void *Renderer::EclipseToolsetUmbraServices::allocateMemory(unsigned int size)
{
    return malloc(size);
}

// From
// src/Tools/0x00469520_Renderer_EclipseToolsetUmbraServices_deallocateMemory.cpp
// FUNCTION: 0x00469520
void Renderer::EclipseToolsetUmbraServices::deallocateMemory(void *block)
{
    free(block);
}

Renderer::EclipseToolsetUmbraServices *MakeEclipseToolsetUmbraServices()
{
    return new Renderer::EclipseToolsetUmbraServices;
}
