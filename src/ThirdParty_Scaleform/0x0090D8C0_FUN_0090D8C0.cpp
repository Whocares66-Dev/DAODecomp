// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

// GFxFontLib::AddFontsFrom (0x0090D910) appends the movie's data definition to the font library's movie list.
typedef GTL::garray_base<GPtr<GFxMovieDataDef>, GTL::garray<GPtr<GFxMovieDataDef> > > GFxMovieDataDefPtrArrayBase;
template<> void GFxMovieDataDefPtrArrayBase::resize(UPInt);
// FUNCTION: 0x0090D8C0 std::garray_base::push_back
template void GFxMovieDataDefPtrArrayBase::push_back(const GPtr<GFxMovieDataDef>&);
