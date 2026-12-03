// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxDisplayContext.h"
#include "gfx/GFxScale9Grid.h"
#include <math.h>

// Returns the default maximum stroke extent (100.0f) for shapes without styles.
// FUNCTION: 0x00944580
const GFxFillStyle *GFxShapeBase::vf10_00944580(UInt *count) const
{
    *count = 0;
    return 0;
}

// The base class's defaults for slots 2, 9, 11 and 14; the exe shares them with other identical functions
// (0x00455850, 0x004137B0, 0x00944580).
void GFxShapeBase::vf02_00455850(const GRectF *)
{
}

void *GFxShapeBase::vf09_004137B0()
{
    return 0;
}

const GFxLineStyle *GFxShapeBase::vf11_00944580(UInt *count) const
{
    *count = 0;
    return 0;
}

void GFxShapeBase::vf14_00455850(Float)
{
}

// FUNCTION: 0x009471C0
void GFxShapeBase::AddRef()
{
    RefCount.ExchangeAdd_NoSync(1);
}

// FUNCTION: 0x00948960
Float GFxShapeBase::vf15_00948960() const
{
    return 100.0f;
}

typedef GTL::garray<GFxMeshSet *> MeshSetPtrArray;

static GINLINE UInt GFx_GetFloatExponent(Float scaleArg)
{
    union {
        Float f;
        UInt32 i;
    } uVar;
    uVar.f = scaleArg;
    return (uVar.i >> 23) & 0xFF;
}

static GINLINE int GFx_ComputeShapeScaleKey(Float scaleArg, bool useEdgeAAArg)
{
    if (useEdgeAAArg)
    {
        Float ts2Var = scaleArg * 0.841f;
        return GFx_GetFloatExponent(ts2Var * ts2Var);
    }

    return GFx_GetFloatExponent(scaleArg) / 2;
}

// FUNCTION: 0x00948970
void GFxShapeBase::vf01_00948970(GRectF *__restrict out) const
{
    out->Left = Bound.Left;
    out->Top = Bound.Top;
    out->Right = Bound.Right;
    out->Bottom = Bound.Bottom;
}

// FUNCTION: 0x00948990
void GFxShapeBase::Release()
{
    if (RefCount.ExchangeAdd_NoSync(-1) - 1 == 0)
        delete this;
}

// FUNCTION: 0x0094B950
GFxShapeBase::GFxShapeBase() : RefCount(1)
{
    Bound = GRectF(0, 0, 0, 0);
    Flags2C = 0;
    HintedGlyphSize = 0;
    PreTessellatedScaleKey = GFC_MAX_SINT32;
}

// FUNCTION: 0x0094B9A0
void GFxShapeBase::Display(GFxDisplayParams &params, bool edgeAADisabled, GFxCharacter *inst)
{
    const GFxRenderConfig &rconfig = *params.Context.GetRenderConfig();

    bool useEdgeAA = rconfig.IsUsingEdgeAA() && (rconfig.IsEdgeAATextured() || !HasTexturedFill()) && !edgeAADisabled &&
                     params.Context.MaskRenderCount == 0;

    GFxMeshSet *meshSet;
    GPtr<GFxScale9GridInfo> s9g;

    if (inst && inst->DoesScale9GridExist())
        s9g = *inst->GetScale9GridInfo(params.Context.GetPixelScale() * rconfig.GetMaxCurvePixelError());

    if (PreTessellatedScaleKey != GFC_MAX_SINT32 && s9g.GetPtr() == 0)
    {
        meshSet = CachedMeshes[PreTessellatedScaleKey];
        if (meshSet && useEdgeAA == meshSet->IsUsingEdgeAA())
        {
            meshSet->Display(params, false);
            return;
        }
    }

    Float maxScale = params.Mat.GetMaxScale();
    if (fabsf(maxScale) < 1e-6f)
    {
        return;
    }

    bool cxformHasAddAlpha = (fabs(params.Cx.M_[3][1]) >= 1.0f);
    if ((fabs(params.Cx.M_[3][0]) < 0.001f) && !cxformHasAddAlpha && params.Context.MaskRenderCount == 0)
        return;

    Float masterScale = params.Context.GetPixelScale() * maxScale;
    int scaleKey = GFx_ComputeShapeScaleKey(masterScale * rconfig.GetMaxCurvePixelError(), useEdgeAA);

    meshSet = 0;
    Float scale9GridKey[GFxScale9GridInfo::KeySize];
    UInt s9gIdx = ~0U;

    MeshSetPtrArray *cachedMeshesS9g = NULL;
    if ((Flags2C & Flags_S9GSupport) && s9g.GetPtr() && (cachedMeshesS9g = (MeshSetPtrArray *)vf09_004137B0()) != NULL)
    {
        for (int m = CachedMeshes.GetLowerBound(); m <= CachedMeshes.GetUpperBound(); m++)
        {
            delete CachedMeshes[m];
            CachedMeshes[m] = 0;
        }

        s9g->MakeKey(scale9GridKey);
        for (UInt i = 0, n = (UInt)cachedMeshesS9g->size(); i < n; ++i)
        {
            GFxMeshSet *m2 = (*cachedMeshesS9g)[i];
            if (m2->Scale9GridFits(scale9GridKey))
            {
                meshSet = m2;
                s9gIdx = i;
                break;
            }

            if (inst == m2->GetCharacterInstance())
            {
                cachedMeshesS9g->remove(i);
                delete m2;
                break;
            }
        }
    }
    else
    {
        meshSet = CachedMeshes[scaleKey];
    }

    if (meshSet)
    {
        if ((cxformHasAddAlpha && !meshSet->GetAllowCxformAddAlpha()) ||
            (meshSet->IsUsingEdgeAA() != useEdgeAA && !meshSet->HasEdgeAAFailed()) ||
            (rconfig.IsOptimizingTriangles() != meshSet->IsOptimizingTriangles()))
        {
            delete meshSet;
            if (cachedMeshesS9g)
                cachedMeshesS9g->remove(s9gIdx);
            else
                CachedMeshes[scaleKey] = 0;
        }
        else
        {
            meshSet->Display(params, (cachedMeshesS9g != NULL));
            return;
        }
    }

    Float screenPixelSize = 20.0f / masterScale;
    Float curveError = screenPixelSize * 0.75f * rconfig.GetMaxCurvePixelError();
    meshSet = new GFxMeshSet(screenPixelSize, curveError, !useEdgeAA, rconfig.IsOptimizingTriangles());

    meshSet->SetAllowCxformAddAlpha(cxformHasAddAlpha);
    vf04(meshSet, curveError, params.Context, s9g);
    if (cachedMeshesS9g)
    {
        meshSet->SetScale9GridKey(scale9GridKey, inst);
        cachedMeshesS9g->push_back(meshSet);
    }
    else
    {
        CachedMeshes[scaleKey] = meshSet;
    }

    meshSet->Display(params, cachedMeshesS9g != 0);
}

void __fastcall FUN_009471D0(GFxShapeBase *);

// The body is 0x00948940 (called by the deleting destructor 0x00949710): the
// cached meshes are deleted, then their array is freed.
GFxShapeBase::~GFxShapeBase()
{
    FUN_009471D0(this);
}

// FUNCTION: 0x00949710 GFxShapeBase::`scalar deleting destructor'
