#pragma once
// GFxGradientParams: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxGradientParams : public GFxState
{

    UInt RadialGradientImageSize;
    bool AdaptiveGradients;

  public:
    GFxGradientParams() : GFxState(State_GradientParams)
    {
        RadialGradientImageSize = 0;
        AdaptiveGradients = true;
    }

    GFxGradientParams(UInt radialSizeArg) : GFxState(State_GradientParams)
    {
        RadialGradientImageSize = radialSizeArg;
        AdaptiveGradients = false;
    }

    inline bool IsAdaptive() const
    {
        return AdaptiveGradients;
    }
    inline void SetAdaptive(bool adaptiveArg)
    {
        AdaptiveGradients = adaptiveArg;
    }

    inline UInt GetRadialImageSize() const
    {
        return RadialGradientImageSize;
    }
    inline void SetRadialImageSize(UInt rszArg)
    {
        RadialGradientImageSize = rszArg;
    }
};
