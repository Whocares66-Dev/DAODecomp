#include "PCH/GUIPCH.h"
#include "GUI/ScaleformMemoryAllocator.h"
#include "GUI/ScaleformDebugMemoryAllocator.h"
#include "GuiMovie.h"
#include "GFxMovieView.h"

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

// From src/GUI/0x00510F40_GUI_ScaleformDebugMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F40
void GUI::ScaleformDebugMemoryAllocator::Free(void *p, int blocktype, const char *pfilename, int line,
                                              const char *pclassname)
{
    ::operator delete(p);
}

// From src/GUI/0x00510F50_GUI_ScaleformDebugMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F50
void *GUI::ScaleformDebugMemoryAllocator::Alloc(unsigned int size, int blocktype, const char *pfilename, int line,
                                                const char *pclassname)
{
    return ::operator new(size);
}

// From src/GUI/0x00510F60_GUI_ScaleformDebugMemoryAllocator_Realloc.cpp
// FUNCTION: 0x00510F60
void *GUI::ScaleformDebugMemoryAllocator::Realloc(void *p, unsigned int size, int blocktype, const char *pfilename,
                                                  int line, const char *pclassname)
{
    return ECMemory::ReallocateOrAllocate(p, size);
}

void GUI::ScaleformDebugMemoryAllocator::FreeAligned(void *p, int blocktype, const char *pfilename, int line,
                                                     const char *pclassname)
{
    ::operator delete(p);
}

// From src/GUI/0x00510F80_GUI_ScaleformDebugMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F80
void *GUI::ScaleformDebugMemoryAllocator::AllocAligned(unsigned int size, unsigned int align, unsigned int extra,
                                                       int blocktype, const char *pfilename, int line,
                                                       const char *pclassname)
{
    return ECMemory::AllocateSwapped(align, size);
}

namespace GUI
{
ScaleformDebugMemoryAllocator g_scaleformDebugAllocator;
}

// FUNCTION: 0x00510FA0
GPtr<GFxMovieView> GuiMovie::GetMovieView()
{
    return movieView;
}
