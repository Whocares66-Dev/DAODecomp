// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxStyles.h"
#include <math.h>

struct Obj
{
    int FUN_009461D0(struct Arg *);
};

// Processes mesh entries and appends a transformed result when needed.
// From src/ThirdParty_Scaleform/0x009489C0_FUN_009489C0.cpp
// FUNCTION: 0x009489C0
void GFxShapeBase::FUN_009489C0(GFxMeshSet *mesh, GCompoundShape *cs, GFxDisplayContext &context,
                                GFxScale9GridInfo *s9g)
{
    GPointF pt;
    GRectF bounds;
    GRenderer::FillTexture ft;
    UInt fillStylesNum = 0;
    const GFxFillStyle *pfillStyles = 0;
    if (Flags2C & Flags_StylesSupport)
        pfillStyles = vf10_00944580(&fillStylesNum);

    if (Flags2C & (Flags_StylesSupport | Flags_S9GSupport))
    {
        if (!s9g)
            goto ordinary;
        if (s9g->CanUseTiling)
        {
            int fillIdx = reinterpret_cast<Obj *>(this)->FUN_009461D0(reinterpret_cast<Arg *>(cs));
            if (fillIdx >= 0)
            {
                pfillStyles[fillIdx].GetFillTexture(&ft, context, 1.0f, 0);

                GMatrix2D m(ft.TextureMatrix);
                m.M_[1][2] = m.M_[0][2] = 0;
                m.Transform(&pt, GPointF(1.0f, 0.0f));
                if (!(fabs(pt.x) > 0.000001f && fabs(pt.y) > 0.000001f))
                {
                    cs->PerceiveBounds(&bounds.Left, &bounds.Top, &bounds.Right, &bounds.Bottom);

                    GFxTexture9Grid t9g;
                    t9g.Compute(*s9g, bounds, mesh->GetScaleMultiplier(), fillIdx);
                    mesh->AddTexture9Grid(t9g);
                    return;
                }
            }
        }
    }
    if (s9g)
    {
        s9g->ComputeImgAdjustRects(*cs, pfillStyles, fillStylesNum);
        GFxShapeCharacterDef::ApplyScale9Grid(cs, *s9g);
    }
ordinary:
    cs->RemoveShortSegments(Float(mesh->GetCurveError() * 0.25));
    mesh->AddTessellatedShape(*cs, pfillStyles, fillStylesNum, &context, *context.GetRenderConfig());
}
