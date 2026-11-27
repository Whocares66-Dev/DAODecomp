#include "GUI/ScaleformDebugMemoryAllocator.h"

namespace ECMemory {}

namespace ECMemory {}

namespace ECMemory {
void *ReallocateOrAllocate(void *ptr, unsigned int size);
}

namespace ECMemory {
void *AllocateSwapped(int poolId, unsigned int size);
}

// From src/GUI/0x00510F40_GUI_ScaleformDebugMemoryAllocator_Free.cpp
// FUNCTION: 0x00510F40
void GUI::ScaleformDebugMemoryAllocator::Free(void *p, int blocktype,
                                              const char *pfilename, int line,
                                              const char *pclassname) {
  ::operator delete(p);
}

// From src/GUI/0x00510F50_GUI_ScaleformDebugMemoryAllocator_Alloc.cpp
// FUNCTION: 0x00510F50
void *GUI::ScaleformDebugMemoryAllocator::Alloc(unsigned int size,
                                                int blocktype,
                                                const char *pfilename, int line,
                                                const char *pclassname) {
  return ::operator new(size);
}

// From src/GUI/0x00510F60_GUI_ScaleformDebugMemoryAllocator_Realloc.cpp
// FUNCTION: 0x00510F60
void *GUI::ScaleformDebugMemoryAllocator::Realloc(void *p, unsigned int size,
                                                  int blocktype,
                                                  const char *pfilename,
                                                  int line,
                                                  const char *pclassname) {
  return ECMemory::ReallocateOrAllocate(p, size);
}

void GUI::ScaleformDebugMemoryAllocator::FreeAligned(void *p, int blocktype,
                                                     const char *pfilename,
                                                     int line,
                                                     const char *pclassname) {
  ::operator delete(p);
}

// From src/GUI/0x00510F80_GUI_ScaleformDebugMemoryAllocator_AllocAligned.cpp
// FUNCTION: 0x00510F80
void *GUI::ScaleformDebugMemoryAllocator::AllocAligned(
    unsigned int size, unsigned int align, unsigned int extra, int blocktype,
    const char *pfilename, int line, const char *pclassname) {
  return ECMemory::AllocateSwapped(align, size);
}

GUI::ScaleformDebugMemoryAllocator g_scaleformDebugMemoryAllocator;
