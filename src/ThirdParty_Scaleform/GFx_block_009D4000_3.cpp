// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GCompoundShape.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GMemory.h"
#include <math.h>
#include <string.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern const GFxState::StateType g_gfxDisplayStateTypes[5];

struct GFxPathBoundsRun
{
    GCompoundShape *pShape;
    unsigned NumVertices;
    unsigned StartVertex;
};

struct GFxDisplayContextInit : public GFxDisplayContext
{
    void Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding, Float pixelScale,
              const Matrix &viewportMatrix);
};

struct GFxGlyphPackerEntry
{
    unsigned short pad;
    unsigned short value;
    int tail;
};

struct GFxGlyphPackerState
{
    int pad0[24];
    unsigned size;
    int pad64[2];
    GFxGlyphPackerEntry **chunks;
    void Set(unsigned index, unsigned short value);
};

// From src/ThirdParty_Scaleform/0x009D59B0_FUN_009D59B0.cpp
// FUNCTION: 0x009D59B0
void GCompoundShape::RemoveShortSegments(GCoordType maxLen)
{
    for (unsigned i = 0; i < Paths.size(); ++i)
    {
        SPath &path = Paths[i];
        if (path.GetNumVertices() > 2)
        {
            unsigned start = path.StartVertex;
            unsigned end = path.GetNumVertices() - 1;
            GPointType prev = Vertices[start];
            for (unsigned j = 1; j < end; ++j)
            {
                unsigned index = start + j;
                GPointType &p = Vertices[index];
                if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) >= maxLen)
                    prev = p;
                else
                    p = prev;
            }
            unsigned index = start + end;
            prev = Vertices[index];
            index = start + end - 1;
            GPointType &p = Vertices[index];
            if (fabsf(p.x - prev.x) + fabsf(p.y - prev.y) < maxLen)
                p = prev;
        }
    }
}

// From src/ThirdParty_Scaleform/0x009D5D20_FUN_009D5D20.cpp
// FUNCTION: 0x009D5D20
void FUN_009D5D20(GFxPathBoundsRun *run, float *minX, float *minY, float *maxX, float *maxY)
{
    for (unsigned i = 0; i < run->NumVertices; ++i)
    {
        const GPointType &pt = run->pShape->GetVertex(run->StartVertex + i);
        if (pt.x < *minX)
            *minX = pt.x;
        if (pt.y < *minY)
            *minY = pt.y;
        if (pt.x > *maxX)
            *maxX = pt.x;
        if (pt.y > *maxY)
            *maxY = pt.y;
    }
}

// From src/ThirdParty_Scaleform/0x009D68A0_FUN_009D68A0.cpp
// FUNCTION: 0x009D68A0
void GFxDisplayContextInit::Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding,
                                 Float pixelScale, const Matrix &viewportMatrix)
{
    GFxState *states[5] = {0, 0, 0, 0, 0};
    pstate->GetStatesAddRef(states, g_gfxDisplayStateTypes, 5);
    pRenderConfig = *static_cast<GFxRenderConfig *>(states[0]);
    _ReadWriteBarrier();
    pGradientParams = *static_cast<GFxGradientParams *>(states[1]);
    _ReadWriteBarrier();
    pImageCreator = *static_cast<GFxImageCreator *>(states[2]);
    _ReadWriteBarrier();
    pFontCacheManager = *static_cast<GFxFontCacheManager *>(states[3]);
    _ReadWriteBarrier();
    pLog = *static_cast<GFxLog *>(states[4]);
    pWeakLib = plib;
    (volatile Float &)PixelScale = pixelScale;
    pRenderStats = 0;
    MaskRenderCount = 0;
    MaskStackIndex = 0;
    MaskStackIndexMax = 0;
    pResourceBinding = pbinding;
    ViewportMatrix = viewportMatrix;
}

// From src/ThirdParty_Scaleform/0x009D6A60_FUN_009D6A60.cpp
// FUNCTION: 0x009D6A60
GFxDisplayContext::GFxDisplayContext(const GFxSharedState *pstate, GFxResourceWeakLib *plib,
                                     GFxResourceBinding *pbinding, Float pixelScale, const Matrix &viewportMatrix)
{
    static_cast<GFxDisplayContextInit *>(this)->Init(pstate, plib, pbinding, pixelScale, viewportMatrix);
}

// From src/ThirdParty_Scaleform/0x009D78C0_FUN_009D78C0.cpp
// FUNCTION: 0x009D78C0
void GFxGlyphPackerState::Set(unsigned index, unsigned short value)
{
    if (index < size)
        chunks[index >> 6][index & 0x3f].value = value;
}
