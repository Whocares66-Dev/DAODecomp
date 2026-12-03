#include "WStringMap.h"
#include "gfx/GFxPlayer.h"

// FUNCTION: 0x00515E40
template <> WStringMap<GPtr<GFxMovieView> >::WStringMap(GPtr<GFxMovieView> v)
{
    defaultValue = v;
}

// FUNCTION: 0x00515F10
template <> WStringMap<GPtr<GFxMovieView> >::~WStringMap()
{
}
