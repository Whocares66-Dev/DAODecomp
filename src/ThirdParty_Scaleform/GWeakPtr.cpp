// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GRefCount.h"

// FUNCTION: 0x00980F50 GWeakPtr<GFxMovieRoot>::operator GPtr<GFxMovieRoot>
GPtr<GFxMovieRoot> LockMovieRoot(GWeakPtr<GFxMovieRoot> &root)
{
    return root.operator GPtr<GFxMovieRoot>();
}
