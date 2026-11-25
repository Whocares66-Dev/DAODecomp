// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

// GFxMovieDefImpl::VisitResources (0x00919C10) copies the bind data's import source movies.
typedef GTL::garray_base<GPtr<GFxMovieDefImpl>, GTL::garray<GPtr<GFxMovieDefImpl> > > GFxMovieDefImplPtrArrayBase;
template<> void GFxMovieDefImplPtrArrayBase::resize(UPInt);
// FUNCTION: 0x00918E10 std::garray_base::operator=
template void GFxMovieDefImplPtrArrayBase::operator=(const GFxMovieDefImplPtrArrayBase&);
