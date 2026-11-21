#include "../../include/GUI/ScaleformDebugMemoryAllocator.h"

namespace ECMemory {
void operator_delete(void* p);
}

namespace ECMemory {
void* operator_new(unsigned int size);
}

namespace ECMemory {
void* ReallocateOrAllocate(void* ptr, unsigned int size);
}

namespace ECMemory {
void* AllocateSwapped(int poolId, unsigned int size);
}

// From src/GUI/0x00510F40_GUI_ScaleformDebugMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F40
void GUI::ScaleformDebugMemoryAllocator::Free(void* p, int a2, int a3, int a4, int a5)
{
    ECMemory::operator_delete(p);
}

// From src/GUI/0x00510F50_GUI_ScaleformDebugMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F50
void* GUI::ScaleformDebugMemoryAllocator::Alloc(unsigned int size, int a2, int a3, int a4, int a5)
{
    return ECMemory::operator_new(size);
}

// From src/GUI/0x00510F60_GUI_ScaleformDebugMemoryAllocator_Realloc.cpp
// FUNCTION: 0x00510F60
void* GUI::ScaleformDebugMemoryAllocator::Realloc(void* p, unsigned int size, int a3, int a4, int a5, int a6)
{
    return ECMemory::ReallocateOrAllocate(p, size);
}

// From src/GUI/0x00510F80_GUI_ScaleformDebugMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F80
void* GUI::ScaleformDebugMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra, int a4, int a5, int a6, int a7)
{
    return ECMemory::AllocateSwapped(align, size);
}

GUI::ScaleformDebugMemoryAllocator g_scaleformDebugMemoryAllocator;
