// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxMovieDef.h"

// FUNCTION: 0x0091DAE0
GFxMovieDefBindStates::GFxMovieDefBindStates(GFxSharedState *sharedStateArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);

    GFxState *statesVar[8];
    for (int i = 0; i < 8; i++)
        statesVar[i] = 0;
    const static GFxState::StateType stateQuery[8] = {
        GFxState::State_FileOpener,       GFxState::State_URLBuilder,
        GFxState::State_ImageCreator,     GFxState::State_ImportVisitor,
        GFxState::State_GradientParams,   GFxState::State_FontPackParams,
        GFxState::State_PreprocessParams, static_cast<GFxState::StateType>(0x1e)};

    sharedStateArg->GetStatesAddRef(statesVar, stateQuery, 8);
    pFileOpener = *(GFxFileOpener *)statesVar[0];
    pURLBulider = *(GFxURLBuilder *)statesVar[1];
    pImageCreator = *(GFxImageCreator *)statesVar[2];
    pImportVisitor = *(GFxImportVisitor *)statesVar[3];
    pGradientParams = *(GFxGradientParams *)statesVar[4];
    pFontPackParams = *(GFxFontPackParams *)statesVar[5];
    pPreprocessParams = *(GFxPreprocessParams *)statesVar[6];
    pFontCompactorParams = *statesVar[7];
}

// FUNCTION: 0x0091DC20 GFxMovieDefBindStates::~GFxMovieDefBindStates

// FUNCTION: 0x0091DF20
GFxMovieDefBindStates::GFxMovieDefBindStates(GFxMovieDefBindStates *otherArg)
{
    SetRefCountMode(GFC_REFCOUNT_THREADSAFE);
    pFileOpener = otherArg->pFileOpener;
    pURLBulider = otherArg->pURLBulider;
    pImageCreator = otherArg->pImageCreator;
    pImportVisitor = otherArg->pImportVisitor;

    pFontPackParams = otherArg->pFontPackParams;
    pGradientParams = otherArg->pGradientParams;
    pPreprocessParams = otherArg->pPreprocessParams;
    pFontCompactorParams = otherArg->pFontCompactorParams;
}

// FUNCTION: 0x0091E090 GFxMovieDefBindStates::`scalar deleting destructor'
