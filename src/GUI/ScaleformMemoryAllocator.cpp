#include "../../include/GUI/ScaleformMemoryAllocator.h"

namespace ECMemory {
void operator_delete(void* p);
}

namespace ECMemory {
void* operator_new(unsigned int size);
}

namespace ECMemory {
void* __cdecl AllocateSwapped(int poolId, unsigned int size);
}

// From src/GUI/0x00510F00_GUI_ScaleformMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F00
void GUI::ScaleformMemoryAllocator::Free(void* block)
{
    ECMemory::operator_delete(block);
}

// From src/GUI/0x00510F10_GUI_ScaleformMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F10
void* GUI::ScaleformMemoryAllocator::Alloc(unsigned int size)
{
    return ECMemory::operator_new(size);
}

// From src/GUI/0x00510F20_GUI_ScaleformMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F20
void* GUI::ScaleformMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra)
{
    return ECMemory::AllocateSwapped(align, size + extra);
}

GUI::ScaleformMemoryAllocator g_scaleformMemoryAllocator;
