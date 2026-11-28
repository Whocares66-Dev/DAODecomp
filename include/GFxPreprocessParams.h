#pragma once
// GFxPreprocessParams: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxPreprocessParams : public GFxState
{
    Float TessellateScale;
    bool TessellateEdgeAA;

  public:
    GFxPreprocessParams(Float tessScaleArg = 1.0f, bool tessEdgeAAArg = true) : GFxState(State_PreprocessParams)
    {
        TessellateScale = tessScaleArg;
        TessellateEdgeAA = tessEdgeAAArg;
    }

    inline Float GetTessellateScale() const
    {
        return TessellateScale;
    }
    inline void SetTessellateScale(Float scaleArg)
    {
        TessellateScale = scaleArg;
    }

    inline bool GetTessellateEdgeAA() const
    {
        return TessellateEdgeAA;
    }
    inline void GetTessellateEdgeAA(bool edgeAAArg)
    {
        TessellateEdgeAA = edgeAAArg;
    }
};
