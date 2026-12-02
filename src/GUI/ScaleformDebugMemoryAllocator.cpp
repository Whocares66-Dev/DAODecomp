// The original translation unit of the object 0x00510F40..0x00510FD0 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "GUI/ScaleformDebugMemoryAllocator.h"

namespace ECMemory
{
void *ReallocateOrAllocate(void *ptr, unsigned int size);

void *AllocateSwapped(int poolId, unsigned int size);

} // namespace ECMemory

#include "GuiMovie.h"
#include "GUI/ScaleformTokenObserver.h"
#include "GUI/GUISystem.h"
#include "Eclipse/IGraphicsInternal.h"
#include "Renderer/ScaleformRenderer.h"
#include "Renderer/GTextureD3D9Impl.h"
#include "TexManager/TextureManager.h"
#include <vector>
#include <string.h>
#include <windows.h>
#include "gfx/GFxPlayer.h"
#include "gfx/GFxEvent.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GImageInfo.h"
#include "GFxMovieView.h"

template <>
StringMap<void *, ECBase::ECString>::Map::iterator StringMap<void *, ECBase::ECString>::Map::_Mybase::lower_bound(
    const ECBase::ECString &);

template <>
StringMap<void *, ECBase::ECString>::Map::size_type StringMap<void *, ECBase::ECString>::Map::_Mybase::erase(
    const ECBase::ECString &);

#pragma intrinsic(_ReadWriteBarrier)

extern "C" void _ReadWriteBarrier();

extern Eclipse::IGraphicsInternal *g_graphics;

template <> void std::vector<int>::resize(size_type);

template <> void std::vector<GFxValue>::resize(unsigned int);

static __forceinline GFxValue &BatchValueAt(ECBase::ECDynArray<GFxValue> &values, const unsigned &index,
                                            GFxValue &fallback)
{
    if (index < values.InlineSize())
    {
        return values.CheckedAt(index);
    }
    return fallback;
}

// Zero-initialized fallback referenced by the original batch reader.
extern GFxValue DAT_00C313D0;

#include "Multithreading/ScopedLock.h"

Multithreading::Mutex g_observerMutex(1, 0);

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

GUI::ScaleformDebugMemoryAllocator g_scaleformDebugMemoryAllocator;

// FUNCTION: 0x00510FA0
GPtr<GFxMovieView> GuiMovie::GetMovieView()
{
    return movieView;
}

#include "GUI/GUIManager.h"

static inline int ScreenWidth(const GUI::ScreenRect &rect)
{
    return rect.right;
}

static inline int ScreenHeight(const GUI::ScreenRect &rect)
{
    return rect.bottom;
}

const char GuiMovie::s_fscRetvalPath[] = "_root.fsc_retval";
