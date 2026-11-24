#pragma once
#define DAO_GFX_LAYER_DEFER  // GFxState.h must not complete the layer before this class is defined
// GFxPreprocessParams: the SDK class as the game has it (loader layer, SR4).
#include "GFxState.h"
#include "GFxLoaderForward.h"

class GFxPreprocessParams : public GFxState
{
    Float TessellateScale;
    bool TessellateEdgeAA;

    public:
    GFxPreprocessParams(Float tessScaleArg=1.0f, bool tessEdgeAAArg=true)
    : GFxState(State_PreprocessParams)
    {
        TessellateScale = tessScaleArg;
        TessellateEdgeAA = tessEdgeAAArg;
    }

    inline Float GetTessellateScale() const { return TessellateScale; }
    inline void SetTessellateScale(Float scaleArg) { TessellateScale = scaleArg; }

    inline bool GetTessellateEdgeAA() const { return TessellateEdgeAA; }
    inline void GetTessellateEdgeAA(bool edgeAAArg) { TessellateEdgeAA = edgeAAArg; }
};

// The loader layer is one unit for game code: any of its headers completes the others (GFxLoaderLayer.h).
#ifndef DAO_GFX_LAYER_ACTIVE
#include "GFxLoaderLayer.h"
#endif
