#include "PCH/GUIPCH.h"
#include "WStringMap.h"
#include "gfx/GFxPlayer.h"

// From src/GUI/0x00515DA0_GuiMovieDefCache_GuiMovieDefCache.cpp
// The address library's GuiMovieDefCache is WStringMap<GPtr<GFxMovieDef> > (its
// constructor 0x00515CE0 is in TemplateInstantiations.cpp): the default value's
// GPtr, the name, then the tree.
// FUNCTION: 0x00515DA0 WStringMap<GPtr<GFxMovieDef> >::~WStringMap
template WStringMap<GPtr<GFxMovieDef> >::~WStringMap();
