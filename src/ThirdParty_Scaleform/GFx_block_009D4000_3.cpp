// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GCompoundShape.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxFontCacheManager.h"
#include "gfx/GFxFontCompactor.h"
#include "gfx/GMatrix2D.h"
#include "gfx/GMemory.h"
#include <math.h>
#include <string.h>

extern "C" void _ReadWriteBarrier(void);
#pragma intrinsic(_ReadWriteBarrier)

extern const GFxState::StateType g_gfxDisplayStateTypes[5];

struct GFxDisplayContextInit : public GFxDisplayContext
{
    void Init(const GFxSharedState *pstate, GFxResourceWeakLib *plib, GFxResourceBinding *pbinding, Float pixelScale,
              const Matrix &viewportMatrix);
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
void GCompoundShape::ExpandPathBounds(const SPath &path, GCoordType *x1, GCoordType *y1, GCoordType *x2, GCoordType *y2)
{
    for (unsigned i = 0; i < path.GetNumVertices(); ++i)
    {
        const GPointType &pt = path.GetVertex(i);
        if (pt.x < *x1)
            *x1 = pt.x;
        if (pt.y < *y1)
            *y1 = pt.y;
        if (pt.x > *x2)
            *x2 = pt.x;
        if (pt.y > *y2)
            *y2 = pt.y;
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
void GFxFontCompactor::SetAdvance(UInt glyphIndex, SInt16 advance)
{
    if (glyphIndex < GlyphInfoTable.size())
        GlyphInfoTable[glyphIndex].AdvanceX = (UInt16)advance;
}
