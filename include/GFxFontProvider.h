#pragma once
// GFxFontProvider: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxFont;

class GFxFontProvider : public GFxState
{
  public:
    GFxFontProvider() : GFxState(State_FontProvider)
    {
    }
    virtual ~GFxFontProvider()
    {
    }

    virtual GFxFont *CreateFont(const char *name, UInt fontFlags) = 0;
};
