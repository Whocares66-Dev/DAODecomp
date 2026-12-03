// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GCompoundShape.h"
#include "gfx/GFxConstShapeWithStyles.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxRenderConfig.h"

// Builds and stores a pre-tessellated mesh set from a shape and render config.
// From src/ThirdParty_Scaleform/0x0094AA90_FUN_0094AA90.cpp
// FUNCTION: 0x0094AA90
void GFxConstShapeWithStyles::PreTessellate(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool edgeAA;
    UInt key;
    union {
        Float t;
        Float inv;
        volatile Float tolerance;
    } work;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        edgeAA = true;
        work.t = scale * 0.8410000205039978;
        work.t *= work.t;
        key = (*(UInt *)&work.t >> 23) & 255;
    }
    else
    {
        edgeAA = false;
        work.t = scale;
        key = (*(UInt *)&work.t >> 24) & 127;
    }
    work.inv = 20.0 / scale;
    PreTessellatedScaleKey = key;
    Float val = work.inv * 0.75 * config.GetMaxCurvePixelError();
    GFxMeshSet *mesh = new GFxMeshSet(work.inv, val, !edgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(val);
    cs.SetNonZeroFill(((Flags2C >> 3) & 1) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);
    GFxSwfPathData::PathsIterator iter = GetNativePathsIterator();
    UInt n = 0;
    const GFxFillStyle *p = vf10_00944580(&n);
    while (!iter.IsFinished())
    {
        if (iter.IsNewShape())
        {
            work.tolerance = val * 0.25;
            cs.RemoveShortSegments(work.tolerance);
            mesh->AddTessellatedShape(cs, p, n, 0, config);
            cs.RemoveAll();
            iter.Skip();
        }
        else
            iter.AddForTessellation(&cs);
    }
    work.tolerance = val * 0.25;
    cs.RemoveShortSegments(work.tolerance);
    mesh->AddTessellatedShape(cs, p, n, 0, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}
