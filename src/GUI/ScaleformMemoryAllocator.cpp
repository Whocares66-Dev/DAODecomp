#include "PCH/GUIPCH.h"
#include "GUI/ScaleformMemoryAllocator.h"

namespace ECMemory
{
}

namespace ECMemory
{
}

namespace ECMemory
{
void *__cdecl AllocateSwapped(int poolId, unsigned int size);
void *__cdecl ReallocateOrAllocate(void *ptr, unsigned int size);
} // namespace ECMemory

// From src/GUI/0x00510F00_GUI_ScaleformMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F00
void GUI::ScaleformMemoryAllocator::Free(void *block)
{
    ::operator delete(block);
}

// From src/GUI/0x00510F10_GUI_ScaleformMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F10
void *GUI::ScaleformMemoryAllocator::Alloc(unsigned int size)
{
    return ::operator new(size);
}

// From src/GUI/0x00510F20_GUI_ScaleformMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F20
void *GUI::ScaleformMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra)
{
    return ECMemory::AllocateSwapped(align, size + extra);
}

void GUI::ScaleformMemoryAllocator::FreeAligned(void *block)
{
    ::operator delete(block);
}

// Realloc is the exe's 0x008192C0, the body Physics::PhysicsAllocator::realloc also has (the linker folds the two).
void *GUI::ScaleformMemoryAllocator::Realloc(void *memory, unsigned int size)
{
    return ECMemory::ReallocateOrAllocate(memory, size);
}

namespace GUI
{
ScaleformMemoryAllocator g_scaleformAllocator;
}
