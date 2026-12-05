#include "PCH/GUIPCH.h"
#include "WStringMap.h"
#include "gfx/GFxPlayer.h"

// FUNCTION: 0x00515E40
template <> inline __declspec(noinline) WStringMap<GPtr<GFxMovieView> >::WStringMap(GPtr<GFxMovieView> v)
{
    defaultValue = v;
}

// FUNCTION: 0x00515F10
template <> inline __declspec(noinline) WStringMap<GPtr<GFxMovieView> >::~WStringMap()
{
}

void dao_emit_WStringMap_GFxMovieView_dtor(WStringMap<GPtr<GFxMovieView> > *p, GPtr<GFxMovieView> v)
{
    new (p) WStringMap<GPtr<GFxMovieView> >(v);
    p->~WStringMap();
}
