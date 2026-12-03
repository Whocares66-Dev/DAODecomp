// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxMesh.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GFxShape.h"

// From src/ThirdParty_Scaleform/0x0094A480_FUN_0094A480.cpp
// FUNCTION: 0x0094A480
void GFxConstShapeNoStyles::FUN_0094A480(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx,
                                         GFxScale9GridInfo *s9g, Float margin) const
{
    GCompoundShape cs;
    cs.SetCurveTolerance(tolerance);
    cs.SetNonZeroFill((Flags2C & 8) != 0);

    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, margin);

    if (s9g)
    {
        s9g->Compute();
        if (Flags2C & Flags_ValidBounds)
            mesh->SetShapeBounds(s9g->AdjustBounds(Bound), margin);
    }

    GFxSwfPathData::PathsIterator it = GetNativePathsIterator();
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            const_cast<GFxConstShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);
            cs.RemoveAll();
            it.Skip();
        }
        else
        {
            it.AddForTessellation(&cs);
        }
    }
    const_cast<GFxConstShapeNoStyles *>(this)->TessellateImpl(mesh, &cs, ctx, s9g);

    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        mesh->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }
}
