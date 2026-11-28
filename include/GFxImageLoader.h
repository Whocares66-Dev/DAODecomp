#pragma once
// GFxImageLoader: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxImageLoader : public GFxState
{
  public:
    GFxImageLoader() : GFxState(State_ImageLoader)
    {
    }

    virtual GImageInfoBase *LoadImage(const char *purl) = 0;
};
