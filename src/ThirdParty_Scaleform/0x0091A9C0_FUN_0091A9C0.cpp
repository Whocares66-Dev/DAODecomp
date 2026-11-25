// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxMovieDef.h"

// Constructs a movie definition and its binding and shared state.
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
