// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

typedef GTL::garray_base<GPtr<GFxMovieDefImpl>, GTL::garray<GPtr<GFxMovieDefImpl> > > GFxMovieDefImplPtrArrayBase;
template<> void GFxMovieDefImplPtrArrayBase::resize(UPInt);

// From src/ThirdParty_Scaleform/0x00918430_FUN_00918430.cpp
// FUNCTION: 0x00918430
GFxMovieDefImpl::~GFxMovieDefImpl()
{
    pBindData->OnMovieDefRelease();
}

// From src/ThirdParty_Scaleform/0x00918E10_FUN_00918E10.cpp
// FUNCTION: 0x00918E10 std::garray_base::operator=
template void GFxMovieDefImplPtrArrayBase::operator=(const GFxMovieDefImplPtrArrayBase&);

// From src/ThirdParty_Scaleform/0x0091A9C0_FUN_0091A9C0.cpp
// FUNCTION: 0x0091A9C0
GFxMovieDefImpl::GFxMovieDefImpl(GFxMovieDataDef* dataDefArg,
GFxMovieDefBindStates* statesArg,
GFxLoaderImpl* loaderImplArg,
UInt loadConstantFlagsArg,
GFxSharedStateImpl *delegateStateArg,
bool fullyLoadedArg)
{
    pBindData = *new BindTaskData(dataDefArg, this,
    loadConstantFlagsArg, fullyLoadedArg);

    pLoaderImpl = loaderImplArg;

    GASSERT(statesArg);
    pBindStates = statesArg;

    pSharedState = *new GFxSharedStateImpl(delegateStateArg);
}
