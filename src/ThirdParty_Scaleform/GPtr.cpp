#include "gfx/GFxPlayer.h"

#pragma inline_depth(0)

// FUNCTION: 0x005109E0 GPtr<GFxMovieView>::~GPtr
void DestroyMovieViewPtr(GPtr<GFxMovieView> *ptr)
{
    ptr->~GPtr<GFxMovieView>();
}

// FUNCTION: 0x00510A00 GPtr<GFxMovieDef>::~GPtr
void DestroyMovieDefPtr(GPtr<GFxMovieDef> *ptr)
{
    ptr->~GPtr<GFxMovieDef>();
}

#pragma inline_depth()

#include "gfx/GRenderer.h"

// CreateAtlasImage (0x00511A70) unwinds its GPtr<GTexture> through this destructor.
#pragma inline_depth(0)
// FUNCTION: 0x005117E0 GPtr<GTexture>::~GPtr
template GPtr<GTexture>::~GPtr();
#pragma inline_depth()
