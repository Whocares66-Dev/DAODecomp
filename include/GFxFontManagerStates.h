#pragma once
// The game's font manager states: a GFxSharedState (the SDK's class, from the
// loader layer) that answers the font related states itself (0x0099E070: font
// lib 0x12, font map 0x14, font provider 0x13, translator 3) and delegates the
// rest to the movie's states at +0x24.
#include "GFxLoader.h"
#include "GRefCountImpl.h"

class GFxFontManagerStates : public GRefCountBase<GFxFontManagerStates>, public GFxSharedState
{
  public:
    GFxFontManagerStates();
    // Inlined into GFxMovieRoot::GFxMovieRoot (0x0095AB60): the four states start empty and the
    // rest are taken from the movie's shared state.
    GFxFontManagerStates(GFxSharedState *pdelegate) : pDelegate(pdelegate)
    {
    }
    GPtr<GFxState> pFontLib;
    GPtr<GFxState> pFontMap;
    GPtr<GFxState> pFontProvider;
    GPtr<GFxState> pTranslator;
    GFxSharedState *pDelegate;

  protected:
    virtual GFxSharedState *GetSharedImpl() const;

  public:
    virtual GFxState *GetStateAddRef(GFxState::StateType type) const;
};
