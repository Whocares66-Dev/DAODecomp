// The original translation unit of the object 0x00000000..0xFFFFFFFF (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFile.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxStream.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeCharacterDef.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GRenderer.h"
#include "gfx/GTessellator.h"
#include "gfx/GStroker.h"
#include "gfx/GFxLoadProcess.h"
#include "gfx/GFxImageResource.h"
#include "gfx/GFxDisplayContext.h"
#include <float.h>
#include <stdlib.h>
#ifdef GFC_BUILD_DEBUG

#endif
#ifdef GFX_SHAPE_MEM_TRACKING
UInt GFx_MT_SwfGeomMem = 0;
UInt GFx_MT_PathsCount = 0;
UInt GFx_MT_GeomMem = 0;
UInt GFx_MT_ShapesCount = 0;
#endif

static int GFx_ReadFillStyles(GTL::garray<GFxFillStyle> *stylesArg, GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{

    UInt fillStyleCountVar = pArg->ReadU8();
    if (tagTypeArg > GFxTag_DefineShape)
    {
        if (fillStyleCountVar == 0xFF)
            fillStyleCountVar = pArg->ReadU16();
    }
    int offVar = pArg->Tell();

    if (stylesArg)
    {
        pArg->LogParse("  GFx_ReadFillStyles: count = %d\n", fillStyleCountVar);

        UInt baseIndexVar = (UInt)stylesArg->size();
        if (fillStyleCountVar)
            stylesArg->resize(baseIndexVar + fillStyleCountVar);
        for (UInt iVar = 0; iVar < fillStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (fillStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadFillStyles, trying to read %d fillstyles "
                       "into no-style shape\n",
                       fillStyleCountVar);
    }
    return offVar;
}

static int GFx_ReadLineStyles(GTL::garray<GFxLineStyle> *stylesArg, GFxLoadProcess *pArg, GFxTagType tagTypeArg)
{

    UInt lineStyleCountVar = pArg->ReadU8();

    pArg->LogParse("  GFx_ReadLineStyles: count = %d\n", lineStyleCountVar);

    if (lineStyleCountVar == 0xFF)
    {
        lineStyleCountVar = pArg->ReadU16();
        pArg->LogParse("  GFx_ReadLineStyles: count2 = %d\n", lineStyleCountVar);
    }

    int offVar = pArg->Tell();

    if (stylesArg)
    {

        UInt baseIndexVar = (UInt)stylesArg->size();
        stylesArg->resize(baseIndexVar + lineStyleCountVar);

        for (UInt iVar = 0; iVar < lineStyleCountVar; iVar++)
        {
            pArg->AlignStream();
            (*stylesArg)[baseIndexVar + iVar].Read(pArg, tagTypeArg);
        }
    }
    else if (lineStyleCountVar > 0)
    {
        pArg->LogError("Error: GFx_ReadLineStyles, trying to read %d linestyles "
                       "into no-style shape\n",
                       lineStyleCountVar);
    }
    return offVar;
}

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

    return GFx_GetFloatExponent(scaleArg) / 2 * 2;
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
template<class ShapeDef, class PathData>
class GFxVirtualPathIterator : public GFxShapeCharacterDef::PathsIterator
{
    typedef typename PathData::PathsIterator NativePathsIterator;
    typedef typename PathData::EdgesIterator NativeEdgesIterator;
    NativePathsIterator PathIter;
    NativeEdgesIterator EdgeIter;
    StateInfo State;
    public:
    GFxVirtualPathIterator(const ShapeDef* pdef) :
    PathIter(pdef->GetNativePathsIterator())
    {
        if(PathIter.IsFinished())
        {
            State.State = StateInfo::St_Finished;
        }
        else
        {
            State.State = StateInfo::St_Setup;
            PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
            EdgeIter = PathIter.GetEdgesIterator();
            EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
        }
    }
    virtual bool GetNext(StateInfo* pcontext)
    {
        *pcontext = State;
        switch(State.State)
        {
            case StateInfo::St_Setup:
            case StateInfo::St_Edge:
            if (EdgeIter.IsFinished())
            {
                State.State = StateInfo::St_NewPath;
                PathIter.AdvanceBy(EdgeIter);
            }
            else
            {
                typename NativeEdgesIterator::Edge edge;
                EdgeIter.GetEdge(&edge);
                State.State = StateInfo::St_Edge;
                State.Edge.Cx = edge.Cx;
                State.Edge.Cy = edge.Cy;
                State.Edge.Ax = edge.Ax;
                State.Edge.Ay = edge.Ay;
                State.Edge.Curve = edge.Curve;
            }
            break;
            case StateInfo::St_NewPath:
            if (PathIter.IsFinished())
            State.State = StateInfo::St_Finished;
            else
            {
                if (PathIter.IsNewShape())
                PathIter.Skip();
                State.State = StateInfo::St_Setup;
                PathIter.GetStyles(&State.Setup.Fill0, &State.Setup.Fill1, &State.Setup.Line);
                EdgeIter = NativeEdgesIterator(PathIter);
                EdgeIter.GetMoveXY(&State.Setup.MoveX, &State.Setup.MoveY);
            }
            break;
            default:;
        }
        return pcontext->State != StateInfo::St_Finished;
    }
};

GFxShapeCharacterDef::GFxShapeCharacterDef()
{
    Bound = GRectF(0,0,0,0);
    PreTessellatedScaleKey = GFC_MAX_SINT32;
    Flags = 0;
    HintedGlyphSize = 0;
}

GFxShapeCharacterDef::~GFxShapeCharacterDef()
{
    ResetCache();
}

void GFxShapeCharacterDef::ResetCache()
{

    for (int iVar = CachedMeshes.GetLowerBound(); iVar <= CachedMeshes.GetUpperBound(); iVar++)
    {
        delete CachedMeshes[iVar];
        CachedMeshes[iVar] = 0;
    }
    PreTessellatedScaleKey = GFC_MAX_SINT32;
}

void GFxShapeCharacterDef::ResetS9GCache(MeshSetPtrArray*& cachedMeshesS9gArg)
{
    if (cachedMeshesS9gArg)
    {
        for (UPInt jVar = 0, nVar = cachedMeshesS9gArg->size(); jVar < nVar; ++jVar)
        {
            delete (*cachedMeshesS9gArg)[jVar];
        }
        cachedMeshesS9gArg->clear();
        delete cachedMeshesS9gArg;
        cachedMeshesS9gArg = NULL;
    }
}

const GFxFillStyle* GFxShapeCharacterDef::GetFillStyles(UInt* stylesNumArg) const
{
    *stylesNumArg = 0;
    return NULL;
}

const GFxLineStyle* GFxShapeCharacterDef::GetLineStyles(UInt* stylesNumArg) const
{
    *stylesNumArg = 0;
    return NULL;
}

#endif
// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "GFxPathAllocator.h"

void __stdcall FUN_009448A0(int a, int b);

void __fastcall FUN_00945E70(unsigned *);

void FUN_00946CF0();

typedef struct
{
    char pad0[0x20];
    unsigned char unk20;
    char pad21[0xb];
    int unk2C, unk30;
    char pad34[0x20];
    int unk54, unk58, unk5C, unk60, unk64, unk68;
    void FUN_00944C90();
} Data;

typedef struct
{
    Data *unk0;
    int unk4;
    void FUN_009459B0(int *out);
} Context;

// Reads coordinate values and advances the underlying stream.

// Gets the two style-related values when output pointers are provided.

struct Source
{
    char pad0[0x2c];
    unsigned flags;
    char pad30[0x0c];
    unsigned value3c;
    unsigned value40;
    unsigned value44;
    unsigned value48;
};

struct Target
{
    Source *source;
    unsigned value4;
    unsigned value8;
    unsigned valuec;
    unsigned value10;
    unsigned value14;
    unsigned value18;
    unsigned value1c;
    float value20;
    Target(Source *s);
};

char __fastcall FUN_00944420(const char *value);

struct Value
{
    int pad[3];
    int a, b, c;
};

struct Arg
{
    char pad[0x1c];
    int kind;
    char pad20[8];
    Value **value;
};

struct Obj
{
    virtual void f0();
    virtual void f1();
    virtual void f2();
    virtual void f3();
    virtual void f4();
    virtual void f5();
    virtual void f6();
    virtual void f7();
    virtual void f8();
    virtual void f9();
    virtual char *f10(int *);
    char pad[0x28];
    unsigned char flags;
    int FUN_009461D0(Arg *arg);
    __forceinline void Select(Arg *&arg, int &result);
};

__forceinline void Obj::Select(Arg *&arg, int &result)
{
    Value *v = *arg->value;
    int b = v->b;
    int a = v->a;
    if ((a < 0) != (b < 0) && v->c < 0)
    {
        if (a < 0)
            a = b;
        arg = 0;
        char *data = f10((int *)&arg);
        if (a < (int)arg && !FUN_00944420(data + a * 40))
        {
            result = -1;
            return;
        }
        result = a;
    }
}

// Selects a nonnegative index when exactly one of two values is negative.

struct ScaleformState
{
    char pad[12];
    int x0, y0, x1, y1;
    char pad1[24];
    unsigned char bits;
    void FUN_00946840(int x, int y, unsigned n);
};

// Updates coordinates and the number of bits required to encode them.

struct GFxConstShapeNoStyles
{
    int pad0[12];
    int unk30;
    void vfunction19(int a, int b);
};

void FUN_00945A70(int shapeData, int a, int b);

struct ScaleformObject
{
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    int pad[7];
    unsigned char state;
    void FUN_00944C90();
    void FUN_00946A30();
};

// Repeats the wrapped operation until its state changes from 3.

extern float DAT_00B4C0F4;

struct ScaleformSettings00947160
{

    volatile float value0;
    volatile float value4;
    volatile unsigned value8;
    volatile unsigned valueC;
    volatile unsigned value10;
    volatile unsigned value14;
    volatile unsigned value18;
    volatile unsigned value1C;
    volatile unsigned value20;
    volatile unsigned value24;
    volatile unsigned value28;
    volatile unsigned value2C;
    volatile unsigned value30;
    volatile unsigned value34;
    volatile unsigned value38;
    volatile float value3C;
    volatile float value40;
    volatile float value44;
    volatile float value48;
    volatile unsigned char value4C;
};

// Initializes the 0x4d-byte Scaleform settings record with defaults.

// FUNCTION: 0x00944590
void GFxShapeBase::vf13_00944590(const GFxFillStyle **pfillStylesArg, UInt *fillStylesNumArg,
                                 const GFxLineStyle **plineStylesArg, UInt *lineStylesNumArg) const
{
    *pfillStylesArg = NULL;
    *fillStylesNumArg = 0;
    *plineStylesArg = NULL;
    *lineStylesNumArg = 0;
}

// FUNCTION: 0x009445C0
void GFxShapeBase::vf12_009445C0(GFxDisplayParams *paramsArg) const
{
    paramsArg->pFillStyles = NULL;
    paramsArg->pLineStyles = NULL;
    paramsArg->FillStylesNum = 0;
    paramsArg->LineStylesNum = 0;
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
void GFxShapeCharacterDef::Display(GFxDisplayContext &contextArg, GFxCharacter* instArg, StackData stackdataArg)
{
    GFxDisplayParams aramsVar(contextArg, stackdataArg.stackMatrix, stackdataArg.stackColor, instArg->GetActiveBlendMode());

    if (HasValidBounds())
    {
        GRectF tboundsVar;

        aramsVar.Mat.EncloseTransform(&tboundsVar, Bound);
        if (!instArg->GetMovieRoot()->GetVisibleFrameRectInTwips().Intersects(tboundsVar))
        {
            if (!(contextArg.GetRenderFlags() & GFxRenderConfig::RF_NoViewCull))
            return;
        }
    }

    if (Flags & Flags_StylesSupport)
    {

        GetFillAndLineStyles(&aramsVar.pFillStyles, &aramsVar.FillStylesNum,
        &aramsVar.pLineStyles, &aramsVar.LineStylesNum);
    }
    Display(aramsVar, (instArg->GetClipDepth() > 0), instArg);
}

void GFxShapeCharacterDef::Display (GFxDisplayParams& aramsArg,
bool edgeAADisabledArg,
GFxCharacter* instArg)
{

    const GFxRenderConfig &rconfigVar = *aramsArg.Context.GetRenderConfig();

#ifdef GFC_NO_FXPLAYER_EDGEAA
    GUNUSED(edgeAADisabledArg);
    bool useEdgeAAVar = 0;
#else
    bool useEdgeAAVar = rconfigVar.IsUsingEdgeAA() &&
    (rconfigVar.IsEdgeAATextured() || !HasTexturedFill()) &&
    !edgeAADisabledArg && aramsArg.Context.MaskRenderCount == 0;
#endif

    GFxMeshSet* meshSetVar;
    GPtr<GFxScale9GridInfo> s9gVar;

    if (instArg && instArg->DoesScale9GridExist())
    s9gVar = *instArg->CreateScale9Grid(aramsArg.Context.GetPixelScale() * rconfigVar.GetMaxCurvePixelError());

    if (PreTessellatedScaleKey != GFC_MAX_SINT32 && s9gVar.GetPtr() == 0)
    {
        meshSetVar = CachedMeshes[PreTessellatedScaleKey];
        if (meshSetVar && useEdgeAAVar == meshSetVar->IsUsingEdgeAA())
        {
            meshSetVar->Display(aramsArg, false);
            return;
        }
    }

    Float maxScaleVar = aramsArg.Mat.GetMaxScale();

    if (fabsf(maxScaleVar) < 1e-6f)
    {

        return;
    }

    bool cxformHasAddAlphaVar = (fabs(aramsArg.Cx.M_[3][1]) >= 1.0f);

    if ((fabs(aramsArg.Cx.M_[3][0]) < 0.001f) && !cxformHasAddAlphaVar && aramsArg.Context.MaskRenderCount == 0)
    return;

    Float masterScaleVar = aramsArg.Context.GetPixelScale() * maxScaleVar;
    int scaleKeyVar = GFx_ComputeShapeScaleKey(masterScaleVar * rconfigVar.GetMaxCurvePixelError(), useEdgeAAVar);

    meshSetVar = 0;
    Float scale9GridKeyVar[GFxScale9GridInfo::KeySize];
    UInt s9gIdxVar = ~0U;

    MeshSetPtrArray* cachedMeshesS9gVar = NULL;
    if ((Flags & Flags_S9GSupport) && s9gVar.GetPtr() && (cachedMeshesS9gVar = GetCachedMeshesS9G()) != NULL)
    {

        for (int mVar = CachedMeshes.GetLowerBound(); mVar <= CachedMeshes.GetUpperBound(); mVar++)
        {
            delete CachedMeshes[mVar];
            CachedMeshes[mVar] = 0;
        }

        s9gVar->MakeKey(scale9GridKeyVar);
        for (UInt iVar = 0, nVar = (UInt)cachedMeshesS9gVar->size(); iVar < nVar; ++iVar)
        {

            GFxMeshSet* m2Var = (*cachedMeshesS9gVar)[iVar];
            if (m2Var->Scale9GridFits(scale9GridKeyVar))
            {
                meshSetVar = m2Var;
                s9gIdxVar = iVar;
                break;
            }

            if (instArg == m2Var->GetCharacterInstance())
            {
                cachedMeshesS9gVar->remove(iVar);
                delete m2Var;
                break;
            }
        }
    }
    else
    {
        meshSetVar = CachedMeshes[scaleKeyVar];
    }

    if (meshSetVar)
    {

        if ((cxformHasAddAlphaVar && !meshSetVar->GetAllowCxformAddAlpha()) ||
        (meshSetVar->IsUsingEdgeAA() != useEdgeAAVar && !meshSetVar->HasEdgeAAFailed()) ||
        (rconfigVar.IsOptimizingTriangles() != meshSetVar->IsOptimizingTriangles()))
        {
            delete meshSetVar;
            if (cachedMeshesS9gVar)
            cachedMeshesS9gVar->remove(s9gIdxVar);
            else
            CachedMeshes[scaleKeyVar] = 0;
        }
        else
        {
            meshSetVar->Display(aramsArg, (cachedMeshesS9gVar != NULL));
            return;
        }
    }

    Float screenPixelSizeVar = 20.0f / masterScaleVar;
    Float curveErrorVar = screenPixelSizeVar * 0.75f * rconfigVar.GetMaxCurvePixelError();
    meshSetVar = new GFxMeshSet(screenPixelSizeVar,
    curveErrorVar,
    !useEdgeAAVar,
    rconfigVar.IsOptimizingTriangles());

#ifndef GFC_NO_FXPLAYER_EDGEAA
    meshSetVar->SetAllowCxformAddAlpha(cxformHasAddAlphaVar);
#endif
    Tessellate(meshSetVar, curveErrorVar, aramsArg.Context, s9gVar);
    if (cachedMeshesS9gVar)
    {
        meshSetVar->SetScale9GridKey(scale9GridKeyVar, instArg);
        cachedMeshesS9gVar->push_back(meshSetVar);
    }
    else
    {
        CachedMeshes[scaleKeyVar] = meshSetVar;
    }

    meshSetVar->Display(aramsArg, cachedMeshesS9gVar != 0);

}

template <class PathData>
void GFxShapeCharacterDef::ComputeBoundImpl(GRectF* r) const
{
    r->Left = 1e10f;
    r->Top = 1e10f;
    r->Right = -1e10f;
    r->Bottom = -1e10f;

    typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
    while(!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            it.Skip();
            continue;
        }

        typename PathData::EdgesIterator edgesIt = it.GetEdgesIterator();
        Float ax, ay;
        edgesIt.GetMoveXY(&ax, &ay);
        r->ExpandToPoint(ax, ay);

        while (!edgesIt.IsFinished())
        {
            typename PathData::EdgesIterator::Edge edge;
            edgesIt.GetEdge(&edge);
            if (edge.Curve)
            {
                Float t, x, y;
                t = GMath2D::CalcQuadCurveExtremum(ax, edge.Cx, edge.Ax);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay,
                    edge.Cx, edge.Cy,
                    edge.Ax, edge.Ay,
                    t, &x, &y);
                    r->ExpandToPoint(x, y);
                }
                t = GMath2D::CalcQuadCurveExtremum(ay, edge.Cy, edge.Ay);
                if (t > 0 && t < 1)
                {
                    GMath2D::CalcPointOnQuadCurve(ax, ay,
                    edge.Cx, edge.Cy,
                    edge.Ax, edge.Ay,
                    t, &x, &y);
                    r->ExpandToPoint(x, y);
                }

            }
            r->ExpandToPoint(edge.Ax, edge.Ay);
            ax = edge.Ax;
            ay = edge.Ay;
        }
        it.AdvanceBy(edgesIt);
    }
}

template <class PathData>
bool GFxShapeCharacterDef::DefPointTestLocalImpl(const GPointF &pt,
bool testShape,
const GFxCharacter* pinst) const
{
    const GFxPointTestCacheProvider *pcache = (pinst) ? pinst->GetPointTestCacheProvider() : NULL;

    GPtr<GFxScale9GridInfo> s9g;

    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = *pinst->CreateScale9Grid(1.0f);
        if (s9g.GetPtr())
        s9g->Compute();
    }

    GRectF b2 = Bound;
    if (!HasValidBounds())
    ComputeBound(&b2);

    if (s9g.GetPtr())
    b2 = s9g->AdjustBounds(b2);

    if (!b2.Contains(pt))
    return false;

    if (!testShape)
    return true;

    const Float curveTolerance = 20.0f;
    const Float halfPixel = curveTolerance / 2;

    if (pcache && HasValidHitResult())
    {
        GPointF &lht = pcache->LastHitTest;

        if (((pt.x - halfPixel) < lht.x) &&
        ((pt.x + halfPixel) > lht.x) &&
        ((pt.y - halfPixel) < lht.y) &&
        ((pt.y + halfPixel) > lht.y) )
        {
            return pcache->LastHitTestResult;
        }

        pcache->LastHitTest = pt;
    }

    bool result = false;
    GFxPointTestCacheProvider::CacheNode* pnode = pcache ? pcache->GetNode() : 0;

    if (!pnode || s9g.GetPtr())
    {
        GCompoundShape cs;
        cs.SetCurveTolerance(curveTolerance);

        typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
        while(!it.IsFinished())
        {
            if (it.IsNewShape())
            {
                if (s9g.GetPtr())
                ApplyScale9Grid(&cs, *s9g);

                if (PointInShape(cs, pt.x, pt.y))
                {
                    if (pcache)
                    {
                        pcache->LastHitTest = pt;
                        pcache->LastHitTestResult = true;
                    }
                    SetValidHitResultFlag(true);
                    return true;
                }

                cs.RemoveAll();
                it.Skip();
            }
            else
            {
                it.AddForTessellation(&cs);
            }
        }

        if (s9g.GetPtr())
        ApplyScale9Grid(&cs, *s9g);

        result = PointInShape(cs, pt.x, pt.y);
        if (pcache)
        {
            pcache->LastHitTest = pt;
            pcache->LastHitTestResult = result;
        }
        SetValidHitResultFlag(true);
        return result;
    }

    if (!pnode->ShapesValid)
    {
        UInt i, ishape, shapesCnt;

        GetShapeAndPathCounts(&shapesCnt, NULL);
        pnode->Shapes.resize(shapesCnt);
        if (pnode->Shapes.size() == shapesCnt)
        {

            for (i = 0; i < shapesCnt; i++)
            pnode->Shapes[i].SetCurveTolerance(curveTolerance);

            ishape = 0;
            typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
            while(!it.IsFinished())
            {
                if (it.IsNewShape())
                {
                    ishape++;
                    it.Skip();
                }
                else
                {
                    it.AddForTessellation(&pnode->Shapes[ishape]);
                }
            }

            pnode->ShapesValid = 1;
        }
    }

    UInt ishape;

    for(ishape = 0; ishape < pnode->Shapes.size(); ishape++)
    {
        if (PointInShape(pnode->Shapes[ishape], pt.x, pt.y))
        {
            result = true;
            break;
        }
    }

    pcache->LastHitTest = pt;
    pcache->LastHitTestResult = result;
    SetValidHitResultFlag(true);
    return result;
}

bool GFxShapeCharacterDef::PointInShape(const GCompoundShape& shapeArg, Float xArg, Float yArg) const
{
    if (shapeArg.PointInShape(xArg, yArg, false))
    return true;

#ifndef GFC_NO_FXPLAYER_STROKER
    if (Flags & Flags_StylesSupport)
    {
        GStroker strokerVar;
        GCompoundShape strokeShapeVar;
        UInt lineStylesNumVar = 0;
        const GFxLineStyle* lineStylesVar = GetLineStyles(&lineStylesNumVar);

        for (UInt iVar = 0; iVar < lineStylesNumVar; iVar++)
        {
            const GFxLineStyle& styleVar = lineStylesVar[iVar];

            strokerVar.SetWidth(styleVar.GetWidth());
            strokerVar.SetLineJoin(GFx_SWFToFxStroke_LineJoin(styleVar.GetJoin()));
            strokerVar.SetStartLineCap(GFx_SWFToFxStroke_LineCap(styleVar.GetStartCap()));
            strokerVar.SetEndLineCap(GFx_SWFToFxStroke_LineCap(styleVar.GetEndCap()));
            if (styleVar.GetJoin() == GFxLineStyle::LineJoin_Miter)
            strokerVar.SetMiterLimit(styleVar.GetMiterSize());

            strokeShapeVar.RemoveAll();
            strokeShapeVar.SetCurveTolerance(shapeArg.GetCurveTolerance());
            strokerVar.GenerateStroke(shapeArg, (int)iVar, strokeShapeVar);
            if (strokeShapeVar.PointInShape(xArg, yArg, true))
            return true;
        }
    }
#endif
    return false;
}

template<class PathData>
void GFxShapeCharacterDef::TessellateImpl(GFxMeshSet *meshSet, Float tolerance,
GFxDisplayContext &context,
GFxScale9GridInfo* s9g,
Float maxStrokeExtent) const
{
    GCompoundShape cs;
    cs.SetCurveTolerance(tolerance);
    cs.SetNonZeroFill(IsNonZeroFill());

    if (HasValidBounds())
    meshSet->SetShapeBounds(Bound, maxStrokeExtent);

#ifdef GFX_GENERATE_SHAPE_FILE

    FILE* fd = fopen("shapes", "at");
    fprintf(fd, "=======BeginShape\n");
    GFx_DumpFillStyles(fd, GetFillStyles());
    GFx_DumpLineStyles(fd, GetLineStyles());
    fclose(fd);
#endif

    if (s9g)
    {
        s9g->Compute();
        if (HasValidBounds())
        meshSet->SetShapeBounds(s9g->AdjustBounds(Bound), maxStrokeExtent);
    }

    typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
    while(!it.IsFinished())
    {
        if (it.IsNewShape())
        {

            AddShapeToMesh(meshSet, &cs, context, s9g);
            cs.RemoveAll();

#ifdef GFX_GENERATE_SHAPE_FILE
            fd = fopen("shapes", "at");
            fprintf(fd, "!======EndShape\n");
            fprintf(fd, "=======BeginShape\n");
            GFx_DumpFillStyles(fd, GetFillStyles());
            GFx_DumpLineStyles(fd, GetLineStyles());
            fclose(fd);
#endif

            it.Skip();
        }
        else
        {
#ifdef GFX_GENERATE_SHAPE_FILE

            FILE* fd = fopen("shapes", "at");
            {
                EdgesIterator eit = it.GetEdgesIterator();

                Float ax, ay;
                UInt fill0, fill1, line;
                it.GetStyles(&fill0, &fill1, &line);
                eit.GetMoveXY(&ax, &ay);

                fprintf(fd, "Path %d %d %d %f %f\n",
                fill0 - 1,
                fill1 - 1,
                line - 1,
                ax,
                ay);

                EdgesIterator::Edge edge;
                while(!eit.IsFinished())
                {
                    eit.GetEdge(&edge);
                    if (edge.Curve)
                    {
                        fprintf(fd, "Curve %f %f %f %f\n",
                        edge.Cx,
                        edge.Cy,
                        edge.Ax,
                        edge.Ay);
                    }
                    else
                    {
                        fprintf(fd, "Line %f %f\n",
                        edge.Ax,
                        edge.Ay);
                    }
                }
            }
            fprintf(fd, "<-------EndPath\n");
            fclose(fd);
#endif

            it.AddForTessellation(&cs);
        }
    }

    AddShapeToMesh(meshSet, &cs, context, s9g);

    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        meshSet->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }

#ifdef GFX_GENERATE_SHAPE_FILE
    fd = fopen("shapes", "at");
    fprintf(fd, "!======EndShape\n");
    fclose(fd);
#endif
}

template<class PathData>
void GFxShapeCharacterDef::PreTessellateImpl
(Float masterScale, const GFxRenderConfig& config, Float maxStrokeExtent)
{
#ifdef GFC_NO_FXPLAYER_EDGEAA
    bool useEdgeAA = 0;
#else
    bool useEdgeAA = config.IsUsingEdgeAA() &&
    (config.IsEdgeAATextured() || !HasTexturedFill());
#endif

    PreTessellatedScaleKey = GFx_ComputeShapeScaleKey(masterScale, useEdgeAA);

    Float screenPixelSize = 20.0f / masterScale;
    Float curveError = screenPixelSize * 0.75f * config.GetMaxCurvePixelError();

    GFxMeshSet* meshSet = new GFxMeshSet(screenPixelSize,
    curveError,
    !useEdgeAA,
    false);
    GCompoundShape cs;
    cs.SetCurveTolerance(curveError);
    cs.SetNonZeroFill(IsNonZeroFill());

    if (HasValidBounds())
    meshSet->SetShapeBounds(Bound, maxStrokeExtent);

    typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
    UInt fillStylesNum = 0;
    const GFxFillStyle* pfillStyles = GetFillStyles(&fillStylesNum);
    while(!it.IsFinished())
    {
        if (it.IsNewShape())
        {

            cs.RemoveShortSegments(curveError / 4);
            meshSet->AddTessellatedShape(cs, pfillStyles, fillStylesNum, (GFxDisplayContext*)0, config);

            cs.RemoveAll();
            it.Skip();
        }
        else
        {
            it.AddForTessellation(&cs);
        }
    }
    cs.RemoveShortSegments(curveError / 4);
    meshSet->AddTessellatedShape(cs, pfillStyles, fillStylesNum, (GFxDisplayContext*)0, config);
    CachedMeshes[PreTessellatedScaleKey] = meshSet;

}

template<class PathData>
void GFxShapeCharacterDef::MakeCompoundShapeImpl(GCompoundShape *cs, Float tolerance) const
{
    cs->RemoveAll();
    cs->SetCurveTolerance(tolerance);
    cs->SetNonZeroFill(IsNonZeroFill());
    typename PathData::PathsIterator it = typename PathData::PathsIterator(this);
    while(!it.IsFinished())
    {
        it.AddForTessellation(cs);
    }
}
#endif
// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
template<class PathData>
UInt32 GFxShapeCharacterDef::ComputeGeometryHashImpl() const
{
    UInt32 hash = 5381;
    UInt shapesCnt = 0, pathsCnt = 0;
    GetShapeAndPathCounts(&shapesCnt, &pathsCnt);
    hash = GFx_ComputeBernsteinHash(&shapesCnt, sizeof(shapesCnt), hash);
    hash = GFx_ComputeBernsteinHash(&pathsCnt, sizeof(pathsCnt), hash);
    typename PathData::PathsIterator pit = typename PathData::PathsIterator(this);

    while(!pit.IsFinished())
    {
        UInt styles[3];
        pit.GetStyles(&styles[0], &styles[1], &styles[2]);
        hash = GFx_ComputeBernsteinHash(&styles, sizeof(styles), hash);

        typename PathData::EdgesIterator eit = pit.GetEdgesIterator();

        Float mx[2];
        eit.GetMoveXY(&mx[0], &mx[1]);
        hash = GFx_ComputeBernsteinHash(&mx, sizeof(mx), hash);

        while (!eit.IsFinished())
        {
            typename PathData::EdgesIterator::PlainEdge edge;
            eit.GetPlainEdge(&edge);
            hash = GFx_ComputeBernsteinHash(&edge.Data, edge.Size * sizeof(SInt32), hash);
        }
        pit.AdvanceBy(eit);
    }
    return hash;
}

template<class PathData>
bool GFxShapeCharacterDef::IsEqualGeometryImpl(const GFxShapeCharacterDef& cmpWith) const
{
    UInt shapesCnt = 0, pathsCnt = 0;
    GetShapeAndPathCounts(&shapesCnt, &pathsCnt);
    UInt cmpWithShapesCnt = 0, cmpWithPathsCnt = 0;
    cmpWith.GetShapeAndPathCounts(&cmpWithShapesCnt, &cmpWithPathsCnt);
    if (shapesCnt != cmpWithShapesCnt || pathsCnt != cmpWithPathsCnt)
    return false;

    typename PathData::PathsIterator pit1 = typename PathData::PathsIterator(this);
    typename PathData::PathsIterator pit2 = typename PathData::PathsIterator(&cmpWith);
    while(!pit1.IsFinished())
    {
        if (pit2.IsFinished())
        return false;

        UInt styles1[3], styles2[3];
        pit1.GetStyles(&styles1[0], &styles1[1], &styles1[2]);
        pit2.GetStyles(&styles2[0], &styles2[1], &styles2[2]);
        if (memcmp(styles1, styles2, sizeof(styles1)) != 0)
        return false;

        typename PathData::EdgesIterator eit1 = pit1.GetEdgesIterator();
        typename PathData::EdgesIterator eit2 = pit2.GetEdgesIterator();

        Float ax1, ay1, ax2, ay2;
        eit1.GetMoveXY(&ax1, &ay1);
        eit2.GetMoveXY(&ax2, &ay2);
        if (ax1 != ax2 || ay1 != ay2)
        return false;

        if (eit1.GetEdgesCount() != eit2.GetEdgesCount())
        return false;

        typename PathData::EdgesIterator::PlainEdge edge1;
        typename PathData::EdgesIterator::PlainEdge edge2;
        while (!eit1.IsFinished())
        {
            if (eit2.IsFinished())
            return false;

            eit1.GetPlainEdge(&edge1);
            eit2.GetPlainEdge(&edge2);

            if (edge1.Size != edge2.Size ||
            memcmp(edge1.Data, edge2.Data, edge1.Size * sizeof(SInt)) != 0)
            return false;
        }
        pit1.AdvanceBy(eit1);
        pit2.AdvanceBy(eit2);
    }
    return true;
}

void GFxShapeCharacterDef::AddShapeToMesh(GFxMeshSet *meshSetArg,
GCompoundShape* csArg,
GFxDisplayContext &contextArg,
GFxScale9GridInfo* s9gArg) const
{
    GRenderer::FillTexture textureVar;
    GFxTexture9Grid t9gVar;
    GRectF t9gClipVar;
    bool useTilingVar = false;

    const GFxFillStyle* fillStylesVar = NULL;
    UInt fillStylesNumVar = 0;
    if (Flags & Flags_StylesSupport)
    {
        fillStylesVar = GetFillStyles(&fillStylesNumVar);
    }

    if ((Flags & (Flags_S9GSupport | Flags_StylesSupport)) && s9gArg && s9gArg->CanUseTiling)
    {

        int texture9GridStyleVar = GetTexture9GridStyle(*csArg);
        if (texture9GridStyleVar >= 0)
        {
            fillStylesVar[texture9GridStyleVar].GetFillTexture(&textureVar, contextArg, 1, 0);
            if (!textureVar.TextureMatrix.IsFreeRotation())
            {

                csArg->PerceiveBounds(&t9gClipVar.Left, &t9gClipVar.Top, &t9gClipVar.Right, &t9gClipVar.Bottom);
                t9gVar.Compute(*s9gArg,
                t9gClipVar,
                textureVar.TextureMatrix,
                meshSetArg->GetScaleMultiplier(),
                texture9GridStyleVar);
                meshSetArg->AddTexture9Grid(t9gVar);
                useTilingVar = true;
            }
        }
    }

    if (!useTilingVar)
    {
        if (s9gArg)
        {
            s9gArg->ComputeImgAdjustRects(*csArg, fillStylesVar, fillStylesNumVar);
            ApplyScale9Grid(csArg, *s9gArg);
        }
        csArg->RemoveShortSegments(meshSetArg->GetCurveError() / 4);
        meshSetArg->AddTessellatedShape(*csArg, fillStylesVar, fillStylesNumVar, contextArg);
    }
}

int GFxShapeCharacterDef::GetTexture9GridStyle(const GCompoundShape& csArg) const
{
    int styleIdxVar = -1;
    if ((Flags & Flags_StylesSupport) && csArg.GetNumPaths() == 1)
    {
        const GCompoundShape::SPath& athVar = csArg.GetPath(0);
        if ((athVar.GetLeftStyle() < 0) != (athVar.GetRightStyle() < 0) && athVar.GetLineStyle() < 0)
        {
            styleIdxVar = (athVar.GetLeftStyle() >= 0) ? athVar.GetLeftStyle() : athVar.GetRightStyle();

            UInt fillStylesNumVar = 0;
            const GFxFillStyle* fillStylesVar = GetFillStyles(&fillStylesNumVar);
            if (styleIdxVar < (int)fillStylesNumVar && !fillStylesVar[styleIdxVar].IsClippedImageFill())
            styleIdxVar = -1;
        }
    }
    return styleIdxVar;
}
#endif

// FUNCTION: 0x00944860
GFxPathAllocator::GFxPathAllocator(UInt ageSizeArg)
    : pFirstPage(0), pLastPage(0), FreeBytes(0), DefaultPageSize((UInt16)ageSizeArg)
{
}

UByte *GFxPathAllocator::AllocRawPath(UInt32 sizeInBytesArg)
{
    return AllocMemoryBlock(sizeInBytesArg, sizeInBytesArg);
}

// FUNCTION: 0x009448A0
UByte *GFxPathAllocator::AllocMemoryBlock(UInt32 sizeForCurrentPageArg, UInt32 sizeInNewPageArg)
{
    UInt sizeVar = sizeInNewPageArg;
    UInt freeBytesVar = FreeBytes;
    if (pLastPage == NULL || FreeBytes < sizeForCurrentPageArg)
    {
        UInt ageSizeVar = DefaultPageSize;
        Page *newPageVar;
        if (sizeVar > ageSizeVar)
        {
            ageSizeVar = sizeVar;
        }
        freeBytesVar = ageSizeVar;
        newPageVar = (Page *)GALLOC(sizeof(Page) + ageSizeVar);
#ifdef GFC_BUILD_DEBUG
        memset(newPageVar, 0xba, sizeof(Page) + ageSizeVar);
#endif
        newPageVar->pNext = NULL;
        newPageVar->PageSize = ageSizeVar;
        if (pLastPage)
        {
            pLastPage->pNext = newPageVar;

            pLastPage->PageSize = pLastPage->PageSize - FreeBytes;
        }
        pLastPage = newPageVar;
        if (!pFirstPage)
            pFirstPage = newPageVar;
    }
    else
    {
        sizeVar = sizeForCurrentPageArg;
    }

    UByte *trVar = pLastPage->GetBufferPtr(freeBytesVar);
#ifdef GFC_BUILD_DEBUG
    memset(trVar, 0xcc, sizeVar);
#endif
    FreeBytes = (UInt16)(freeBytesVar - sizeVar);

    return trVar;
}

// FUNCTION: 0x00944920
bool GFxPathAllocator::ReallocLastBlock(UByte *trArg, UInt32 oldSizeArg, UInt32 newSizeArg)
{
    GASSERT(newSizeArg <= oldSizeArg);
    if (newSizeArg < oldSizeArg && pLastPage && IsInPage(pLastPage, trArg))
    {
        UPInt offVar = trArg - pLastPage->GetBufferPtr();
        if (pLastPage->PageSize - (offVar + oldSizeArg) == FreeBytes)
        {
            UPInt newFreeBytesVar = pLastPage->PageSize - (offVar + newSizeArg);
            if (newFreeBytesVar < 65536)
                FreeBytes = UInt16(newFreeBytesVar);
        }
    }
    return false;
}

// FUNCTION: 0x00944980
void GFxPathAllocator::SetDefaultPageSize(UInt dpsArg)
{
    if (pFirstPage == NULL)
    {
        GASSERT(dpsArg < 65536);
        DefaultPageSize = (UInt16)dpsArg;
    }
}

// FUNCTION: 0x009449A0
void GFxPathPacker::Reset()
{
    Fill0 = Fill1 = Line = 0;
    Ax = Ay = Ex = Ey = 0;
    EdgesIndex = 0;
    CurvesNum = 0;
    LinesNum = 0;
    EdgesNumBits = 0;
    NewShape = 0;
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
bool GFxConstShapeNoStylesDef::DefPointTestLocal(const GPointF &ptArg,
bool testShapeArg,
const GFxCharacter* instArg) const
{
    return DefPointTestLocalImpl<GFxSwfPathData>(ptArg, testShapeArg, instArg);
}

void GFxConstShapeNoStylesDef::PreTessellate(Float masterScaleArg, const GFxRenderConfig& configArg)
{
    PreTessellateImpl<GFxSwfPathData>(masterScaleArg, configArg);
}

void GFxConstShapeNoStylesDef::Tessellate(GFxMeshSet *meshSetArg, Float toleranceArg,
GFxDisplayContext &contextArg,
GFxScale9GridInfo* s9gArg) const
{
    TessellateImpl<GFxSwfPathData>(meshSetArg, toleranceArg, contextArg, s9gArg);
}

void GFxConstShapeNoStylesDef::MakeCompoundShape(GCompoundShape *csArg, Float toleranceArg) const
{
    MakeCompoundShapeImpl<GFxSwfPathData>(csArg, toleranceArg);
}

UInt32 GFxConstShapeNoStylesDef::ComputeGeometryHash() const
{

    UInt memszVar = GFxSwfPathData::GetMemorySize(pPaths);
    return GFx_ComputeBernsteinHash(pPaths, memszVar, 0);
}

bool GFxConstShapeNoStylesDef::IsEqualGeometry(const GFxShapeCharacterDef& cmpWithArg) const
{
    if (cmpWithArg.GetPathDataType() == GFxConstShapeNoStylesDef::GetPathDataType())
    {

        const GFxConstShapeNoStylesDef* cmpWithShapeVar =
        static_cast<const GFxConstShapeNoStylesDef*>(&cmpWithArg);
        UInt memszVar = GFxSwfPathData::GetMemorySize(pPaths);
        UInt cmpWithMemszVar = GFxSwfPathData::GetMemorySize(cmpWithShapeVar->pPaths);
        if (memszVar != cmpWithMemszVar)
        return false;
        bool resVar = (memcmp(pPaths, cmpWithShapeVar->pPaths, memszVar) == 0);
        GASSERT(resVar == IsEqualGeometryImpl<GFxSwfPathData>(cmpWithArg));
        return resVar;
    }
    return IsEqualGeometryImpl<GFxSwfPathData>(cmpWithArg);
}

void GFxConstShapeNoStylesDef::ComputeBound(GRectF* rArg) const
{
    ComputeBoundImpl<GFxSwfPathData>(rArg);
}

void GFxConstShapeNoStylesDef::Read(GFxLoadProcess* pArg, GFxTagType tagTypeArg, UInt lenInBytesArg, bool withStyleArg)
{
    Read(pArg, tagTypeArg, lenInBytesArg, withStyleArg, NULL, NULL);
}

#endif

// FUNCTION: 0x00944A00
static UInt GFx_ReadUInt(const UByte *pArg, UInt szArg)
{
    UInt resVar = 0;
    for (UInt iVar = 0, shiftVar = 0; iVar < szArg; ++iVar, shiftVar += 8)
    {
        resVar |= ((UInt)pArg[iVar]) << shiftVar;
    }
    return resVar;
}

// The two helpers above are used by the set-aside bodies below; these two
// callers keep them compiled (as separate functions, as in the exe) until those
// return.

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
void GFxConstShapeNoStylesDef::Read(GFxLoadProcess* pArg, GFxTagType tagTypeArg, UInt lenInBytesArg, bool withStyleArg,
GFxFillStyleArray* fillStylesArg, GFxLineStyleArray* lineStylesArg)
{
    SetValidHitResultFlag(false);
    GFxPathAllocator* pathAllocatorVar = pArg->GetPathAllocator();
    GFxStream* inVar = pArg->GetStream();
    GASSERT(pathAllocatorVar);

    int stylesLenVar;
    if (withStyleArg)
    {
        int curOffsetVar = inVar->Tell();

        SetValidBoundsFlag(true);
        inVar->ReadRect(&Bound);

        if ((tagTypeArg == GFxTag_DefineShape4) || (tagTypeArg == GFxTag_DefineFont3))
        {
            GRectF rectBoundVar;
            inVar->ReadRect(&rectBoundVar);
            SetRectBoundsLocal(rectBoundVar);

            inVar->ReadU8();
        }
        else
        SetRectBoundsLocal(Bound);

        GFx_ReadFillStyles(fillStylesArg, pArg, tagTypeArg);
        GFx_ReadLineStyles(lineStylesArg, pArg, tagTypeArg);
        stylesLenVar = inVar->Tell() - curOffsetVar;
        GASSERT((int)stylesLenVar >= 0);
        GASSERT((int)(lenInBytesArg - stylesLenVar) >= 0);
    }
    else
    stylesLenVar = 0;

#ifndef GFX_USE_CUSTOM_PACKER

    UInt shapeLenVar = (UInt)lenInBytesArg - stylesLenVar;
    UInt memBlockSizeVar = shapeLenVar;
    UInt originalShapeLenVar = shapeLenVar;
    memBlockSizeVar += 1;
    UByte athFlagsVar = (UByte)
    ((tagTypeArg > GFxTag_DefineShape) ? GFxSwfPathData::Flags_HasExtendedFillNum : 0);
    if (withStyleArg)
    {
        if (fillStylesArg && fillStylesArg->size() > 0)
        {
            athFlagsVar |= GFxSwfPathData::Flags_HasFillStyles;
            memBlockSizeVar += 2;
        }
        if (lineStylesArg && lineStylesArg->size() > 0)
        {
            athFlagsVar |= GFxSwfPathData::Flags_HasLineStyles;
            memBlockSizeVar += 2;
        }
    }
#ifdef GFC_BUILD_DEBUG

    memBlockSizeVar += 4;
#endif

    UInt geomCntInBytesVar = 4;
    memBlockSizeVar += geomCntInBytesVar * 2;

    UInt memBlockSizeInBytesVar;
    if (memBlockSizeVar < (1U<<8))
    memBlockSizeInBytesVar = 1;
    else if (memBlockSizeVar < (1U<<16))
    memBlockSizeInBytesVar = 2;
    else if (memBlockSizeVar < (1U<<24))
    memBlockSizeInBytesVar = 3;
    else
    memBlockSizeInBytesVar = 4;
    memBlockSizeVar += memBlockSizeInBytesVar;
    athFlagsVar |= ((memBlockSizeInBytesVar - 1) << GFxSwfPathData::Shift_NumBytesInMemCnt) &
    GFxSwfPathData::Mask_NumBytesInMemCnt;

    UByte *memBlockVar = pathAllocatorVar->AllocRawPath(memBlockSizeVar);
    UByte *trVar = memBlockVar;

#ifdef GFC_BUILD_DEBUG

    *trVar++ = GFxSwfPathData::Signature & 0xFF;
    *trVar++ = (GFxSwfPathData::Signature >> 8) & 0xFF;
    *trVar++ = (GFxSwfPathData::Signature >> 16) & 0xFF;
    *trVar++ = (GFxSwfPathData::Signature >> 24) & 0xFF;
#endif

    *trVar++ = athFlagsVar;

    trVar += memBlockSizeInBytesVar;

    if (athFlagsVar & GFxSwfPathData::Flags_HasFillStyles)
    {
        UPInt fnVar = fillStylesArg->size();
        GASSERT(fnVar <= 65535);
        *trVar++ = UInt8(fnVar & 0xFF);
        *trVar++ = UInt8((fnVar >> 8) & 0x7F);
    }
    if (athFlagsVar & GFxSwfPathData::Flags_HasLineStyles)
    {
        UPInt fnVar = lineStylesArg->size();
        GASSERT(fnVar <= 65535);
        *trVar++ = UInt8(fnVar & 0xFF);
        *trVar++ = UInt8((fnVar >> 8) & 0x7F);
    }

    inVar->Align();
    inVar->ReadToBuffer(trVar, shapeLenVar);

    Float sfactorVar = 1.0f;
    if (tagTypeArg == GFxTag_DefineFont3)
    {
        sfactorVar = 1.0f / 20.0f;
        Flags |= Flags_Sfactor20;
    }

    GFxStream* originalStreamVar = inVar;
    GFxStream ssVar(trVar, shapeLenVar, inVar->GetLog(), inVar->GetParseControl());
    inVar = &ssVar;
    pArg->SetAltStream(inVar);

    inVar->Align();
    int numFillBitsVar = inVar->ReadUInt(4);
    int numLineBitsVar = inVar->ReadUInt(4);

    if (withStyleArg)
    inVar->LogParse("  ShapeCharacter read: nfillbits = %d, nlinebits = %d\n", numFillBitsVar, numLineBitsVar);

    int fillBaseVar = 0;
    int lineBaseVar = 0;
    int moveXVar = 0, moveYVar = 0;
    SInt numMoveBitsVar = 0;
    UInt totalPathsCountVar = 0;
    UInt totalShapesCountVar = 0;
    int curEdgesCountVar = 0;
    int curPathsCountVar = 0;
    bool shapeIsCorruptedVar = false;

#define SHAPE_LOG 0
#ifdef GFX_SHAPE_MEM_TRACKING
    int __startingFileOffset = inVar->Tell();
#endif

    while(!shapeIsCorruptedVar)
    {
        int typeFlagVar = inVar->ReadUInt1();
        if (typeFlagVar == 0)
        {

            int flagsVar = inVar->ReadUInt(5);
            if (flagsVar == 0) {

                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }
                break;
            }
            if (flagsVar & 0x01)
            {

                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                numMoveBitsVar = inVar->ReadUInt(5);
                moveXVar = inVar->ReadSInt(numMoveBitsVar);
                moveYVar = inVar->ReadSInt(numMoveBitsVar);

                if (inVar->IsVerboseParseShape())
                inVar->LogParseShape("  ShapeCharacter read: moveto %4g %4g\n", (Float) moveXVar * sfactorVar, (Float) moveYVar * sfactorVar);
            }
            if ((flagsVar & 0x02) && numFillBitsVar > 0)
            {

                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numFillBitsVar);
                if (inVar->IsVerboseParseShape())
                {
                    if (styleVar > 0)
                    {
                        styleVar += fillBaseVar;
                    }
                    inVar->LogParseShape("  ShapeCharacter read: fill0 = %d\n", styleVar);
                }
            }
            if ((flagsVar & 0x04) && numFillBitsVar > 0)
            {

                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numFillBitsVar);
                if (inVar->IsVerboseParseShape())
                {
                    if (styleVar > 0)
                    {
                        styleVar += fillBaseVar;
                    }
                    inVar->LogParseShape("  ShapeCharacter read: fill1 = %d\n", styleVar);
                }
            }
            if ((flagsVar & 0x08) && numLineBitsVar > 0)
            {

                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

                int styleVar = inVar->ReadUInt(numLineBitsVar);
                if (styleVar > 0)
                {
                    styleVar += lineBaseVar;
                }

                if (inVar->IsVerboseParseShape())
                inVar->LogParseShape("  ShapeCharacter read: line = %d\n", styleVar);
            }
            if (flagsVar & 0x10)
            {
                GASSERT(tagTypeArg >= 22);

                inVar->LogParse("  ShapeCharacter read: more fill styles\n");

                if (curPathsCountVar > 0)
                {
                    ++totalShapesCountVar;
                    curPathsCountVar = 0;
                }
                if (curEdgesCountVar > 0)
                {
                    ++totalPathsCountVar;
                    curEdgesCountVar = 0;
                    ++curPathsCountVar;
                }

#ifdef GFX_SHAPE_MEM_TRACKING
                int __offset = inVar->Tell();
#endif
                fillBaseVar = fillStylesArg ? (int)fillStylesArg->size() : 0;
                lineBaseVar = lineStylesArg ? (int)lineStylesArg->size() : 0;

                int foffVar = GFx_ReadFillStyles(fillStylesArg, pArg, tagTypeArg);
                int moffVar = inVar->Tell();
                int loffVar = GFx_ReadLineStyles(lineStylesArg, pArg, tagTypeArg);
                int eoffVar = inVar->Tell();

                if (moffVar != foffVar)
                {
                    if (foffVar > moffVar || UInt(moffVar) > originalShapeLenVar)
                    {
                        shapeIsCorruptedVar = true;
                        break;
                    }
                    else
                    {

                        memmove(trVar + foffVar, trVar + moffVar, loffVar - moffVar);
                        loffVar -= moffVar - foffVar;
                        moffVar = foffVar;
                    }
                }
                if (loffVar != eoffVar)
                {
                    if (loffVar > eoffVar || UInt(eoffVar) > originalShapeLenVar)
                    {
                        shapeIsCorruptedVar = true;
                        break;
                    }
                    else
                    {

                        memmove(trVar + loffVar, trVar + eoffVar, shapeLenVar - eoffVar);
                        shapeLenVar -= eoffVar - loffVar;
                    }
                }
                inVar->SetPosition(loffVar);

                numFillBitsVar = inVar->ReadUInt(4);
                numLineBitsVar = inVar->ReadUInt(4);
#ifdef GFX_SHAPE_MEM_TRACKING
                __startingFileOffset -= (inVar->Tell() - __offset);
#endif
            }
        }
        else
        {

            int edgeFlagVar = inVar->ReadUInt1();
            ++curEdgesCountVar;
            if (edgeFlagVar == 0)
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                SInt cxVar = inVar->ReadSInt(numbitsVar);
                SInt cyVar = inVar->ReadSInt(numbitsVar);
                SInt axVar = inVar->ReadSInt(numbitsVar);
                SInt ayVar = inVar->ReadSInt(numbitsVar);

                if (inVar->IsVerboseParseShape())
                {
                    inVar->LogParseShape("  ShapeCharacter read: curved edge   = %4g %4g - %4g %4g - %4g %4g\n",
                    (Float) moveXVar * sfactorVar, (Float) moveYVar * sfactorVar,
                    (Float) (moveXVar + cxVar) * sfactorVar, (Float) (moveYVar + cyVar) * sfactorVar,
                    (Float) (moveXVar + cxVar + axVar ) * sfactorVar, (Float) (moveYVar + cyVar + ayVar ) * sfactorVar);
                }
                moveXVar += axVar + cxVar;
                moveYVar += ayVar + cyVar;
            }
            else
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                int lineFlagVar = inVar->ReadUInt1();
                SInt dxVar = 0, dyVar = 0;
                if (lineFlagVar)
                {

                    dxVar = inVar->ReadSInt(numbitsVar);
                    dyVar = inVar->ReadSInt(numbitsVar);
                }
                else
                {
                    int vertFlagVar = inVar->ReadUInt1();
                    if (vertFlagVar == 0) {

                        dxVar = inVar->ReadSInt(numbitsVar);
                    } else {

                        dyVar = inVar->ReadSInt(numbitsVar);
                    }
                }

                if (inVar->IsVerboseParseShape())
                {
                    inVar->LogParseShape("  ShapeCharacter read: straight edge = %4g %4g - %4g %4g\n",
                    (Float)moveXVar * sfactorVar, (Float)moveYVar * sfactorVar,
                    (Float)(moveXVar + dxVar) * sfactorVar, (Float)(moveYVar + dyVar) * sfactorVar);
                }
                moveXVar += dxVar;
                moveYVar += dyVar;
            }
        }

        shapeIsCorruptedVar = ((UInt)inVar->Tell() > originalShapeLenVar);
    }
    if (!shapeIsCorruptedVar)
    {

        UInt newMemBlockSizeVar = memBlockSizeVar - (originalShapeLenVar - shapeLenVar);

        UInt maxGeomCntVar = GTL::gmax(totalShapesCountVar, totalPathsCountVar);
        if (maxGeomCntVar < (1U<<8))
        geomCntInBytesVar = 1;
        else if (maxGeomCntVar < (1U<<16))
        geomCntInBytesVar = 2;
        else if (maxGeomCntVar < (1U<<24))
        geomCntInBytesVar = 3;
        else
        geomCntInBytesVar = 4;

        newMemBlockSizeVar = newMemBlockSizeVar - 2*4 + 2*geomCntInBytesVar;
        UByte* geomCntVar = memBlockVar + newMemBlockSizeVar - 2*geomCntInBytesVar;
        geomCntVar = GFx_WriteUInt(geomCntVar, totalShapesCountVar, geomCntInBytesVar);
        geomCntVar = GFx_WriteUInt(geomCntVar, totalPathsCountVar, geomCntInBytesVar);

        if (memBlockSizeVar > newMemBlockSizeVar)
        {
            pathAllocatorVar->ReallocLastBlock(memBlockVar, memBlockSizeVar, newMemBlockSizeVar);
        }

        UInt offsetVar = 0;
#ifdef GFC_BUILD_DEBUG

        if (memBlockSizeVar > newMemBlockSizeVar)
        memset(memBlockVar + newMemBlockSizeVar, 0xFB, memBlockSizeVar - newMemBlockSizeVar);
        offsetVar += 4;
#endif

        memBlockVar[offsetVar++] |= ((geomCntInBytesVar - 1) << GFxSwfPathData::Shift_NumBytesInGeomCnt) &
        GFxSwfPathData::Mask_NumBytesInGeomCnt;

        GASSERT(newMemBlockSizeVar != 0);
        GFx_WriteUInt(memBlockVar + offsetVar, newMemBlockSizeVar, memBlockSizeInBytesVar);

        GASSERT(newMemBlockSizeVar == GFxSwfPathData::GetMemorySize(memBlockVar));
#ifdef GFC_BUILD_DEBUG
        {
            UInt sc = 0, pc = 0;
            GFxSwfPathData::GetShapeAndPathCounts(memBlockVar, &sc, &pc);
            GASSERT(totalShapesCountVar == sc && totalPathsCountVar == pc);
        }
#endif
    }
    else
    {

        inVar->LogWarning("Error: Corrupted shape detected in file %s\n",
        originalStreamVar->GetFileName().ToCStr());

        UInt offsetVar = 0;
        memBlockVar[offsetVar++] = 0;

        UInt newMemBlockSizeVar = 1 + 1 + 1 + 1 + 1 + 1;
#ifdef GFC_BUILD_DEBUG
        newMemBlockSizeVar += 4;
        offsetVar += 4;
#endif
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        memBlockVar[offsetVar++] = 0;
        if (memBlockSizeVar > newMemBlockSizeVar)
        {
            pathAllocatorVar->ReallocLastBlock(memBlockVar, memBlockSizeVar, newMemBlockSizeVar);
        }
    }
    pPaths = memBlockVar;
    pArg->SetAltStream(NULL);
#else

    inVar->Align();
    int NumFillBits = inVar->ReadUInt(4);
    int NumLineBits = inVar->ReadUInt(4);

    if (withStyleArg)
    inVar->LogParse("  ShapeCharacter read: nfillbits = %d, nlinebits = %d\n", NumFillBits, NumLineBits);

    int FillBase = 0;
    int LineBase = 0;
    int moveXVar = 0, moveYVar = 0;
    SInt numMoveBitsVar = 0;
    GFxPathPacker CurrentPath;

#define SHAPE_LOG 0
#ifdef GFX_SHAPE_MEM_TRACKING
    int __startingFileOffset = inVar->Tell();
#endif

    for (;;) {
        int TypeFlag = inVar->ReadUInt1();
        if (TypeFlag == 0)
        {

            int flagsVar = inVar->ReadUInt(5);
            if (flagsVar == 0) {

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);
                }

                break;
            }
            if (flagsVar & 0x01)
            {

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);
                }

                numMoveBitsVar = inVar->ReadUInt(5);
                moveXVar = inVar->ReadSInt(numMoveBitsVar);
                moveYVar = inVar->ReadSInt(numMoveBitsVar);

                CurrentPath.SetMoveTo(moveXVar, moveYVar, numMoveBitsVar);

                inVar->LogParseShape("  ShapeCharacter read: moveto %4g %4g\n", (Float) moveXVar * sfactorVar, (Float) moveYVar * sfactorVar);
            }
            if ((flagsVar & 0x02)
            && NumFillBits > 0)
            {

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);
                    CurrentPath.SetMoveTo(moveXVar, moveYVar, numMoveBitsVar);
                }
                int styleVar = inVar->ReadUInt(NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                CurrentPath.SetFill0(styleVar);

                inVar->LogParseShape("  ShapeCharacter read: fill0 = %d\n", styleVar);
            }
            if ((flagsVar & 0x04)
            && NumFillBits > 0)
            {

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);
                    CurrentPath.SetMoveTo(moveXVar, moveYVar, numMoveBitsVar);
                }
                int styleVar = inVar->ReadUInt(NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                CurrentPath.SetFill1(styleVar);

                inVar->LogParseShape("  ShapeCharacter read: fill1 = %d\n", styleVar);
            }
            if ((flagsVar & 0x08)
            && NumLineBits > 0)
            {

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);
                    CurrentPath.SetMoveTo(moveXVar, moveYVar, numMoveBitsVar);
                }
                int styleVar = inVar->ReadUInt(NumLineBits);
                if (styleVar > 0)
                {
                    styleVar += LineBase;
                }
                CurrentPath.SetLine(styleVar);

                inVar->LogParseShape("  ShapeCharacter read: line = %d\n", styleVar);
            }
            if (flagsVar & 0x10)
            {
                GASSERT(tagTypeArg >= 22);

                inVar->LogParse("  ShapeCharacter read: more fill styles\n");

                if (! CurrentPath.IsEmpty())
                {
                    CurrentPath.Pack(pathAllocatorVar, &Paths);

                    CurrentPath.SetFill0(0);
                    CurrentPath.SetFill1(0);
                    CurrentPath.SetLine(0);
                }

                CurrentPath.SetNewShape();
                CurrentPath.Pack(pathAllocatorVar, &Paths);
#ifdef GFX_SHAPE_MEM_TRACKING
                int __offset = inVar->Tell();
#endif
                FillBase = fillStylesArg ? (int)fillStylesArg->size() : 0;
                LineBase = lineStylesArg ? (int)lineStylesArg->size() : 0;
                GFx_ReadFillStyles(fillStylesArg, pArg, tagTypeArg);
                GFx_ReadLineStyles(lineStylesArg, pArg, tagTypeArg);
                NumFillBits = inVar->ReadUInt(4);
                NumLineBits = inVar->ReadUInt(4);
#ifdef GFX_SHAPE_MEM_TRACKING
                __startingFileOffset -= (inVar->Tell() - __offset);
#endif
            }
        }
        else
        {

            int EdgeFlag = inVar->ReadUInt1();
            if (EdgeFlag == 0)
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                SInt cxVar = inVar->ReadSInt(numbitsVar);
                SInt cyVar = inVar->ReadSInt(numbitsVar);
                SInt axVar = inVar->ReadSInt(numbitsVar);
                SInt ayVar = inVar->ReadSInt(numbitsVar);

                CurrentPath.AddCurve(cxVar, cyVar, axVar, ayVar, numbitsVar);

                inVar->LogParseShape("  ShapeCharacter read: curved edge   = %4g %4g - %4g %4g - %4g %4g\n",
                (Float) moveXVar * sfactorVar, (Float) moveYVar * sfactorVar,
                (Float) (moveXVar + cxVar) * sfactorVar, (Float) (moveYVar + cyVar) * sfactorVar,
                (Float) (moveXVar + cxVar + axVar ) * sfactorVar, (Float) (moveYVar + cyVar + ayVar ) * sfactorVar);

                moveXVar += axVar + cxVar;
                moveYVar += ayVar + cyVar;
            }
            else
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                int LineFlag = inVar->ReadUInt1();

                SInt dxVar = 0, dyVar = 0;
                if (LineFlag)
                {

                    dxVar = inVar->ReadSInt(numbitsVar);
                    dyVar = inVar->ReadSInt(numbitsVar);
                }
                else
                {
                    int VertFlag = inVar->ReadUInt1();
                    if (VertFlag == 0) {

                        dxVar = inVar->ReadSInt(numbitsVar);
                    } else {

                        dyVar = inVar->ReadSInt(numbitsVar);
                    }
                }

                inVar->LogParseShape("  ShapeCharacter read: straight edge = %4g %4g - %4g %4g\n",
                (Float)moveXVar * sfactorVar, (Float)moveYVar * sfactorVar,
                (Float)(moveXVar + dxVar) * sfactorVar, (Float)(moveYVar + dyVar) * sfactorVar);

                CurrentPath.AddLineTo(dxVar, dyVar, numbitsVar);

                moveXVar += dxVar;
                moveYVar += dyVar;
            }
        }
    }
#endif

#ifdef GFX_SHAPE_MEM_TRACKING
    GFx_MT_SwfGeomMem += (inVar->Tell() - __startingFileOffset);
    if(withStyleArg)
    {
        printf("Shapes memory statistics:\n"
        "   ShapesCount = %d, PathsCount = %d, SwfGeomMem = %d, AllocatedMem = %d\n",
        GFx_MT_ShapesCount, GFx_MT_PathsCount, GFx_MT_SwfGeomMem, GFx_MT_GeomMem);
    }
#endif

    UPInt iVar, nVar;

    Flags &= (~Flags_TexturedFill);
    if (fillStylesArg)
    {
        for (iVar = 0, nVar = fillStylesArg->size(); iVar < nVar; iVar++)
        {
            if ((*fillStylesArg)[iVar].GetType() != 0)
            {
                Flags |= Flags_TexturedFill;
                break;
            }
        }
    }

    if (Flags & Flags_StylesSupport)
    {
        Float maxStrokeExtentVar = 1.0f;
        if (lineStylesArg)
        {
            for(iVar = 0, nVar = lineStylesArg->size(); iVar < nVar; iVar++)
            maxStrokeExtentVar = GTL::gmax(maxStrokeExtentVar, (*lineStylesArg)[iVar].GetStrokeExtent());
        }
        SetMaxStrokeExtent(maxStrokeExtentVar);
    }
}

void GFxConstShapeNoStylesDef::GetShapeAndPathCounts(UInt* shapesCntArg, UInt* pathsCntArg) const
{
    return GFxSwfPathData::GetShapeAndPathCounts(pPaths, shapesCntArg, pathsCntArg);
}

GFxShapeCharacterDef::PathsIterator* GFxConstShapeNoStylesDef::GetPathsIterator() const
{
    GFxVirtualPathIterator<GFxConstShapeNoStylesDef, GFxSwfPathData>* swfIterVar =
    new GFxVirtualPathIterator<GFxConstShapeNoStylesDef, GFxSwfPathData>(this);
    return swfIterVar;
}

GFxSwfPathData::PathsIterator::PathsIterator(const GFxShapeCharacterDef* defArg) :
pShapeDef(static_cast<const GFxConstShapeNoStylesDef*>(defArg)),
Stream(pShapeDef->GetNativePathData(), INT_MAX, NULL, NULL),
Record(Rec_None),
Sfactor((defArg->GetFlags() & GFxShapeCharacterDef::Flags_Sfactor20) ? 1.0f/20.0f : 1.0f)
{
#ifdef GFC_BUILD_DEBUG

    UInt32 sig;
    if (Stream.ReadU32(&sig))
    {
        GUNUSED(sig);
        GASSERT(sig == Signature);
    }
#endif

    PathFlags = Stream.ReadU8();

    UInt memSizeInBytesVar = ((PathFlags & GFxSwfPathData::Mask_NumBytesInMemCnt) >>
    GFxSwfPathData::Shift_NumBytesInMemCnt) + 1;
    Stream.SetPosition(Stream.Tell() + memSizeInBytesVar);

    if (PathFlags & Flags_HasFillStyles)
    CurFillStylesNum = Stream.ReadU16();
    else
    CurFillStylesNum = 0;
    if (PathFlags & Flags_HasLineStyles)
    CurLineStylesNum = Stream.ReadU16();
    else
    CurLineStylesNum = 0;
    FillBase = LineBase = 0;
    NumFillBits = Stream.ReadUInt(4);
    NumLineBits = Stream.ReadUInt(4);
    MoveX = MoveY = 0;
    CurEdgesCount = 0;
    CurPathsCount = 0;
    Fill0 = Fill1 = Line = 0;
    ReadNextEdge();
}

GFxSwfPathData::PathsIterator::PathsIterator(const GFxSwfPathData::PathsIterator& pArg) :
Stream(pArg.Stream), Fill0(pArg.Fill0), Fill1(pArg.Fill1), Line(pArg.Line), Record(pArg.Record),
PathsCount(pArg.PathsCount), ShapesCount(pArg.ShapesCount), MoveX(pArg.MoveX), MoveY(pArg.MoveY),
FillBase(pArg.FillBase), LineBase(pArg.LineBase), CurFillStylesNum(pArg.CurFillStylesNum),
CurLineStylesNum(pArg.CurLineStylesNum), NumFillBits(pArg.NumFillBits),
NumLineBits(pArg.NumLineBits), CurEdgesCount(pArg.CurEdgesCount), CurPathsCount(pArg.CurPathsCount),
PathFlags(pArg.PathFlags), Ax(pArg.Ax), Ay(pArg.Ay), Cx(pArg.Cx), Cy(pArg.Cy), Dx(pArg.Dx), Dy(pArg.Dy),
Sfactor(pArg.Sfactor)
{}

void GFxSwfPathData::PathsIterator::AddForTessellation(GCompoundShape *csArg)
{
    EdgesIterator itVar = GetEdgesIterator();

    Float axVar, ayVar;
    itVar.GetMoveXY(&axVar, &ayVar);
    UInt fill0Var, fill1Var, lineVar;
    GetStyles(&fill0Var, &fill1Var, &lineVar);
    csArg->BeginPath(fill0Var - 1, fill1Var - 1, lineVar - 1, axVar, ayVar);

    EdgesIterator::Edge edgeVar;
    while(!itVar.IsFinished())
    {
        itVar.GetEdge(&edgeVar);
        if (edgeVar.Curve)
        csArg->AddCurve(edgeVar.Cx, edgeVar.Cy, edgeVar.Ax, edgeVar.Ay);
        else
        csArg->AddVertex(edgeVar.Ax, edgeVar.Ay);
    }
    AdvanceBy(itVar);
}

void GFxSwfPathData::PathsIterator::SkipComplex()
{

    EdgesIterator(*this).CalcEdgesCount();
}

void GFxSwfPathData::PathsIterator::ReadNextEdge()
{
    while(!IsFinished())
    {
        ReadNext();
        if (Record != Rec_NonEdge)
        break;
    }
}

#if 0
#define LOG_SHAPE0(s) printf(s)
#define LOG_SHAPE1(s, p1) printf(s, p1)
#define LOG_SHAPE2(s, p1, p2) printf(s, p1, p2)
#define LOG_SHAPE3(s, p1, p2, p3) printf(s, p1, p2, p3)
#define LOG_SHAPE4(s, p1, p2, p3, p4) printf(s, p1, p2, p3, p4)
#define LOG_SHAPE5(s, p1, p2, p3, p4, p5) printf(s, p1, p2, p3, p4, p5)
#define LOG_SHAPE6(s, p1, p2, p3, p4, p5, p6) printf(s, p1, p2, p3, p4, p5, p6)
#else
#define LOG_SHAPE0(s)
#define LOG_SHAPE1(s, p1)
#define LOG_SHAPE2(s, p1, p2)
#define LOG_SHAPE3(s, p1, p2, p3)
#define LOG_SHAPE4(s, p1, p2, p3, p4)
#define LOG_SHAPE5(s, p1, p2, p3, p4, p5)
#define LOG_SHAPE6(s, p1, p2, p3, p4, p5, p6)
#endif

void GFxSwfPathData::PathsIterator::ReadNext()
{
    GFxStream* inVar = &Stream;

    LOG_SHAPE0("SHAPE decode: start\n");

    do
    {
        int typeFlagVar = inVar->ReadUInt1();
        if (typeFlagVar == 0)
        {

            int flagsVar = inVar->ReadUInt(5);
            if (flagsVar == 0)
            {

                Record = Rec_EndOfShape;
                LOG_SHAPE0("  SHAPE decode: end-of-shape\n");
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }
                break;
            }
            if (flagsVar & 0x01)
            {

                Record = Rec_NonEdge;
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt numMoveBitsVar = inVar->ReadUInt(5);
                MoveX = inVar->ReadSInt(numMoveBitsVar);
                MoveY = inVar->ReadSInt(numMoveBitsVar);

                LOG_SHAPE3("  SHAPE decode: numbits = %d, moveto %d %d\n",
                numMoveBitsVar, MoveX, MoveY);
            }
            if ((flagsVar & 0x02) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                UInt styleVar = inVar->ReadUInt(NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill0 = styleVar;

                LOG_SHAPE1("  SHAPE decode: fill0 = %d\n", styleVar);
            }
            if ((flagsVar & 0x04) && NumFillBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = inVar->ReadUInt(NumFillBits);
                if (styleVar > 0)
                {
                    styleVar += FillBase;
                }
                Fill1 = styleVar;

                LOG_SHAPE1("  SHAPE decode: fill1 = %d\n", styleVar);
            }
            if ((flagsVar & 0x08) && NumLineBits > 0)
            {
                Record = Rec_NonEdge;

                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                int styleVar = inVar->ReadUInt(NumLineBits);
                if (styleVar > 0)
                {
                    styleVar += LineBase;
                }
                Line = styleVar;

                LOG_SHAPE1("  SHAPE decode: line = %d\n", styleVar);
            }
            if (flagsVar & 0x10)
            {
                Record = Rec_NewShape;

                if (CurPathsCount > 0)
                {
                    ++ShapesCount;
                    CurPathsCount = 0;
                }
                if (CurEdgesCount > 0)
                {
                    ++PathsCount;
                    CurEdgesCount = 0;
                    ++CurPathsCount;
                }

                Fill0 = Fill1 = Line = 0;

                inVar->Align();
                UInt fsnVar = inVar->ReadU8();
                if (fsnVar == 0xFF && PathFlags & Flags_HasExtendedFillNum)
                fsnVar = inVar->ReadU16();
                UInt lsnVar = inVar->ReadU8();
                if (lsnVar == 0xFF)
                lsnVar = inVar->ReadU16();
                FillBase = CurFillStylesNum;
                LineBase = CurLineStylesNum;
                CurFillStylesNum += fsnVar;
                CurLineStylesNum += lsnVar;

                NumFillBits = inVar->ReadUInt(4);
                NumLineBits = inVar->ReadUInt(4);

                LOG_SHAPE2("  SHAPE decode: more fill styles, numfillbits = %d, numlinebint = %d\n",
                NumFillBits, NumLineBits);
            }
        }
        else
        {

            int edgeFlagVar = inVar->ReadUInt1();
            ++CurEdgesCount;
            if (edgeFlagVar == 0)
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                Cx = inVar->ReadSInt(numbitsVar);
                Cy = inVar->ReadSInt(numbitsVar);
                Ax = inVar->ReadSInt(numbitsVar);
                Ay = inVar->ReadSInt(numbitsVar);

                Record = Rec_CurveEdge;

                LOG_SHAPE5("  SHAPE decode: curved edge, numbits = %d,  %d %d - %d %d\n",
                numbitsVar, Cx, Cy, Ax, Ay);
            }
            else
            {

                UInt numbitsVar = 2 + inVar->ReadUInt(4);
                int lineFlagVar = inVar->ReadUInt1();

                Dx = 0, Dy = 0;
                if (lineFlagVar)
                {

                    Dx = inVar->ReadSInt(numbitsVar);
                    Dy = inVar->ReadSInt(numbitsVar);
                }
                else
                {
                    int vertFlagVar = inVar->ReadUInt1();
                    if (vertFlagVar == 0) {

                        Dx = inVar->ReadSInt(numbitsVar);
                    } else {

                        Dy = inVar->ReadSInt(numbitsVar);
                    }
                }

                LOG_SHAPE4("  SHAPE decode: straight edge, numbits = %d, lineFl = %d, Dx = %d, Dy = %d\n",
                numbitsVar, lineFlagVar, Dx, Dy);
                Record = Rec_StraightEdge;
            }
        }
    } while(0);
    LOG_SHAPE0("SHAPE decode: end\n");
}

UInt GFxSwfPathData::PathsIterator::GetEdgesCount() const
{
    PathsIterator itVar(*this);
    return EdgesIterator(itVar).CalcEdgesCount();
}

GFxSwfPathData::EdgesIterator::EdgesIterator(GFxSwfPathData::PathsIterator& athIterArg) :
pPathIter(&athIterArg)
{
    EdgeIndex = 0;
    if (!(pPathIter->Record & PathsIterator::Rec_EdgeMask) && !pPathIter->IsFinished())
    pPathIter->ReadNextEdge();
}

void GFxSwfPathData::EdgesIterator::GetMoveXY(Float* pxArg, Float* pyArg)
{
    *pxArg = pPathIter->MoveX * pPathIter->Sfactor;
    *pyArg = pPathIter->MoveY * pPathIter->Sfactor;
}

bool GFxSwfPathData::EdgesIterator::IsFinished() const
{
    return pPathIter->IsFinished () || !(pPathIter->Record & PathsIterator::Rec_EdgeMask);
}

UInt GFxSwfPathData::EdgesIterator::GetEdgesCount() const
{
    PathsIterator itVar(*pPathIter);
    EdgesIterator eitVar = itVar.GetEdgesIterator();
    return eitVar.CalcEdgesCount();
}

UInt GFxSwfPathData::EdgesIterator::CalcEdgesCount()
{
    while(!IsFinished())
    {
        PlainEdge edgeVar;
        GetPlainEdge(&edgeVar);
    }
    return EdgeIndex;
}

void GFxSwfPathData::EdgesIterator::GetEdge(Edge* edgeArg, bool doLines2CurveConvArg)
{
    GASSERT(pPathIter->Record == PathsIterator::Rec_StraightEdge ||
    pPathIter->Record == PathsIterator::Rec_CurveEdge);
    if (pPathIter->Record == PathsIterator::Rec_CurveEdge)
    {
        edgeArg->Cx = (pPathIter->Cx + pPathIter->MoveX) * pPathIter->Sfactor;
        edgeArg->Cy = (pPathIter->Cy + pPathIter->MoveY) * pPathIter->Sfactor;
        edgeArg->Ax = (pPathIter->Ax + pPathIter->Cx + pPathIter->MoveX) * pPathIter->Sfactor;
        edgeArg->Ay = (pPathIter->Ay + pPathIter->Cy + pPathIter->MoveY) * pPathIter->Sfactor;
        edgeArg->Curve = 1;
        pPathIter->MoveX += pPathIter->Cx + pPathIter->Ax;
        pPathIter->MoveY += pPathIter->Cy + pPathIter->Ay;
    }
    else if (pPathIter->Record == PathsIterator::Rec_StraightEdge)
    {
        edgeArg->Ax = (pPathIter->Dx + pPathIter->MoveX) * pPathIter->Sfactor;
        edgeArg->Ay = (pPathIter->Dy + pPathIter->MoveY) * pPathIter->Sfactor;
        if (doLines2CurveConvArg)
        {
            edgeArg->Cx = (pPathIter->Dx * 0.5f + pPathIter->MoveX) * pPathIter->Sfactor;
            edgeArg->Cy = (pPathIter->Dy * 0.5f + pPathIter->MoveY) * pPathIter->Sfactor;
            edgeArg->Curve = 1;
        }
        else
        edgeArg->Curve = 0;
        pPathIter->MoveX += pPathIter->Dx;
        pPathIter->MoveY += pPathIter->Dy;
    }
    ++EdgeIndex;
    pPathIter->ReadNext();
}

void GFxSwfPathData::EdgesIterator::GetPlainEdge(PlainEdge* edgeArg)
{
    GASSERT(pPathIter->Record == PathsIterator::Rec_StraightEdge ||
    pPathIter->Record == PathsIterator::Rec_CurveEdge);
    SInt32* pVar = edgeArg->Data;
    if (pPathIter->Record == PathsIterator::Rec_CurveEdge)
    {
        *pVar++ = pPathIter->Cx;
        *pVar++ = pPathIter->Cy;
        *pVar++ = pPathIter->Ax;
        *pVar++ = pPathIter->Ay;
    }
    else if (pPathIter->Record == PathsIterator::Rec_StraightEdge)
    {
        *pVar++ = pPathIter->Dx;
        *pVar++ = pPathIter->Dy;
    }
    edgeArg->Size = (UInt)(pVar - edgeArg->Data);
    ++EdgeIndex;
    pPathIter->ReadNext();
}
#endif

// FUNCTION: 0x00945A50
UInt GFxSwfPathData::GetMemorySize(const UByte *pathsArg)
{
    UInt offsetVar = 0;
#ifdef GFC_BUILD_DEBUG
    offsetVar += 4;
#endif
    UByte athFlagsVar = pathsArg[offsetVar];
    ++offsetVar;
    UInt memSizeInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInMemCnt) >> GFxSwfPathData::Shift_NumBytesInMemCnt) + 1;
    const UByte *memSizeVar = pathsArg + offsetVar;
    UInt memSizePtrVar = GFx_ReadUInt(memSizeVar, memSizeInBytesVar);
    return memSizePtrVar;
}

// FUNCTION: 0x00945A70
void GFxSwfPathData::GetShapeAndPathCounts(const UByte *pathsArg, UInt *shapesCntArg, UInt *pathsCntArg)
{
    UInt offsetVar = 0;
#ifdef GFC_BUILD_DEBUG
    offsetVar += 4;
#endif
    UByte athFlagsVar = pathsArg[offsetVar];
    ++offsetVar;
    UInt memSizeInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInMemCnt) >> GFxSwfPathData::Shift_NumBytesInMemCnt) + 1;
    UInt geomCntInBytesVar =
        ((athFlagsVar & GFxSwfPathData::Mask_NumBytesInGeomCnt) >> GFxSwfPathData::Shift_NumBytesInGeomCnt) + 1;
    const UByte *memSizeVar = pathsArg + offsetVar;
    UInt memSizePtrVar = GFx_ReadUInt(memSizeVar, memSizeInBytesVar);
    const UByte *cntsVar = pathsArg + memSizePtrVar - 2 * geomCntInBytesVar;
    if (shapesCntArg)
        *shapesCntArg = GFx_ReadUInt(cntsVar, geomCntInBytesVar);
    cntsVar += geomCntInBytesVar;
    if (pathsCntArg)
        *pathsCntArg = GFx_ReadUInt(cntsVar, geomCntInBytesVar);
}

// FUNCTION: 0x00945AF0
void GFxPathData::EdgesIterator::GetEdge(Edge *edgeArg, bool doLines2CurveConvArg)
{
    if (EdgeIndex < EdgesCount)
    {
        SInt32 cxVar, cyVar, axVar, ayVar;
        bool curveVar = false;
        if (pVertices16)
        {
            if (CurEdgesInfoMask > 0x8000)
            {
                CurEdgesInfo = *pVertices16++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                cxVar = *pVertices16++;
                cyVar = *pVertices16++;
                axVar = *pVertices16++;
                ayVar = *pVertices16++;
                curveVar = true;
            }
            else
            {
                cxVar = axVar = *pVertices16++;
                cyVar = ayVar = *pVertices16++;
            }
        }
        else
        {
            GASSERT(pVertices32);

            if ((CurEdgesInfoMask & 0xFFFFFFFFu) == 0)
            {
                CurEdgesInfo = *pVertices32++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                cxVar = *pVertices32++;
                cyVar = *pVertices32++;
                axVar = *pVertices32++;
                ayVar = *pVertices32++;
                curveVar = true;
            }
            else
            {
                cxVar = axVar = *pVertices32++;
                cyVar = ayVar = *pVertices32++;
            }
        }
        if (curveVar)
        {
            edgeArg->Cx = (cxVar + MoveX) * Sfactor;
            edgeArg->Cy = (cyVar + MoveY) * Sfactor;
            edgeArg->Ax = (axVar + cxVar + MoveX) * Sfactor;
            edgeArg->Ay = (ayVar + cyVar + MoveY) * Sfactor;
            edgeArg->Curve = 1;
            MoveX += cxVar + axVar;
            MoveY += cyVar + ayVar;
        }
        else
        {
            edgeArg->Ax = (axVar + MoveX) * Sfactor;
            edgeArg->Ay = (ayVar + MoveY) * Sfactor;
            if (doLines2CurveConvArg)
            {
                edgeArg->Cx = (axVar * 0.5f + MoveX) * Sfactor;
                edgeArg->Cy = (ayVar * 0.5f + MoveY) * Sfactor;
                edgeArg->Curve = 1;
            }
            else
                edgeArg->Curve = 0;
            MoveX += axVar;
            MoveY += ayVar;
        }
        ++EdgeIndex;
        CurEdgesInfoMask <<= 1;
    }
}

// FUNCTION: 0x00945CE0
void GFxPathData::EdgesIterator::GetPlainEdge(PlainEdge *edgeArg)
{
    if (EdgeIndex < EdgesCount)
    {
        SInt32 *pVar = edgeArg->Data;
        if (pVertices16)
        {
            if (CurEdgesInfoMask > 0x8000)
            {
                CurEdgesInfo = *pVertices16++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
            }
            else
            {
                *pVar++ = *pVertices16++;
                *pVar++ = *pVertices16++;
            }
        }
        else
        {
            GASSERT(pVertices32);

            if ((CurEdgesInfoMask & 0xFFFFFFFFu) == 0)
            {
                CurEdgesInfo = *pVertices32++;
                CurEdgesInfoMask = 1;
            }
            if (CurEdgesInfo & CurEdgesInfoMask)
            {
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
            }
            else
            {
                *pVar++ = *pVertices32++;
                *pVar++ = *pVertices32++;
            }
        }
        ++EdgeIndex;
        CurEdgesInfoMask <<= 1;
        edgeArg->Size = (UInt)(pVar - edgeArg->Data);
    }
}

// From src/ThirdParty_Scaleform/0x00945E10_FUN_00945E10.cpp
// FUNCTION: 0x00945E10
Target::Target(Source *s)
{
    source = s;
    value4 = s->value3c;
    value8 = s->value3c;
    valuec = s->value40;
    value10 = s->value44;
    value14 = s->value48;
    value18 = 0;
    value1c = s->value40;
    volatile float temp;
    if (s->flags & 2)
        temp = 0.05000000074505806f;
    else
        temp = 1.0f;
    value20 = temp;
}

// FUNCTION: 0x00945E70
void GFxPathData::PathsIterator::CheckPage()
{
    const void *pageVar = GFxPathAllocator::GetPagePtr(Paths.pPaths, Paths.PathsPageOffset);
    if (!GFxPathAllocator::IsInPage(pageVar, CurPathsPtr))
    {
        const void *nextPageVar;
        if ((nextPageVar = GFxPathAllocator::GetNextPage(pageVar, &CurPathsPtr)) != NULL)
        {
            Paths.pPaths = CurPathsPtr;
            Paths.PathsPageOffset = GFxPathAllocator::GetPageOffset(nextPageVar, CurPathsPtr);
        }
    }
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
GRectF GFxShapeCharacterDef::GetBoundsLocal() const
{
    return Bound;
}

#endif

// FUNCTION: 0x00945FA0
void GFxShapeCharacterDef::ApplyScale9Grid(GCompoundShape *shapeArg, const GFxScale9GridInfo &sgArg)
{
    UInt iVar;
    for (iVar = 0; iVar < shapeArg->GetNumVertices(); ++iVar)
    {
        GPointType &vVar = shapeArg->GetVertex(iVar);
        sgArg.Transform(&vVar.x, &vVar.y);
    }
}

GFxPathAllocator::~GFxPathAllocator()
{
    for (Page *curPageVar = pFirstPage; curPageVar;)
    {
        Page *nextPageVar = curPageVar->pNext;
        GFREE(curPageVar);
        curPageVar = nextPageVar;
    }
}

// FUNCTION: 0x00946260
UByte *GFxPathAllocator::AllocPath(UInt edgesDataSizeArg, UInt athSizeArg, UInt edgeSizeArg)
{
    UInt freeBytesVar = FreeBytes;
    UInt sizeVar = 1 + athSizeArg * 3 + edgesDataSizeArg;
    UInt sizeForCurrentPageVar = sizeVar;

    if (edgesDataSizeArg > 0)
    {

        UInt deltaVar = 0;
        if (pLastPage)
        {
            UByte *trVar = pLastPage->GetBufferPtr(freeBytesVar) + 1;

            deltaVar = (UInt)(((UPInt)trVar) & (athSizeArg - 1));
            deltaVar = ((deltaVar + athSizeArg - 1) & (~(athSizeArg - 1))) - deltaVar;

            UInt delta2Var = (UInt)((UPInt)trVar + deltaVar + athSizeArg * 3) & (edgeSizeArg - 1);
            delta2Var = ((delta2Var + edgeSizeArg - 1) & (~(edgeSizeArg - 1))) - delta2Var;

            deltaVar += delta2Var;
        }
        sizeForCurrentPageVar += deltaVar;
        if (!pLastPage || FreeBytes < sizeForCurrentPageVar)
        {

            deltaVar = (1 + (athSizeArg - 1)) & (~(athSizeArg - 1));
            deltaVar =
                (deltaVar + athSizeArg * 3 + (edgeSizeArg - 1)) & (~(edgeSizeArg - 1)) + edgesDataSizeArg - sizeVar;
        }
        sizeVar += deltaVar;
    }
    UByte *trVar = AllocMemoryBlock(sizeForCurrentPageVar, sizeVar);
    return trVar;
}

static inline UInt GFx_BitsToUInt(SInt valueArg)
{

    return (valueArg == 0) ? 0 : (((UInt)GTL::gabs(valueArg)) << 1);
}

static inline UByte GFx_BitCountSInt(SInt valueArg)
{
    return GBitsUtil::BitCount32(GFx_BitsToUInt(valueArg));
}

static inline UByte GFx_BitCountSInt(SInt value1Arg, SInt value2Arg)
{
    return GBitsUtil::BitCount32(GFx_BitsToUInt(value1Arg) | GFx_BitsToUInt(value2Arg));
}

static inline UByte GFx_BitCountSInt(SInt value1Arg, SInt value2Arg, SInt value3Arg, SInt value4Arg)
{
    return GBitsUtil::BitCount32(GFx_BitsToUInt(value1Arg) | GFx_BitsToUInt(value2Arg) | GFx_BitsToUInt(value3Arg) |
                                 GFx_BitsToUInt(value4Arg));
}

template <size_t alignSize, typename T> inline static T GFx_AlignedPtr(T ptr)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
}

template <typename T> inline static T GFx_AlignedPtr(T ptr, size_t alignSize)
{
    return (T)(size_t(ptr + alignSize - 1) & (~(alignSize - 1)));
}

// FUNCTION: 0x00946330
void GFxPathPacker::Pack(GFxPathAllocator *allocatorArg, GFxPathData::PathsInfo *pathsInfoArg)
{

    GASSERT((Fill0 & 0x80000000) == 0);
    GASSERT((Fill1 & 0x80000000) == 0);
    GASSERT((Line & 0x80000000) == 0);

    UInt fillNumBitsVar = GBitsUtil::BitCount32(Fill0 | Fill1 | Line);
    UByte *bufVar = 0;

    if (NewShape)
    {
        bufVar = allocatorArg->AllocPath(0, 0, 0);
        *bufVar = 0;
    }
    else if (fillNumBitsVar <= 8 && EdgesNumBits <= 16 && EdgesIndex <= 4)
    {

        UByte flagsVar = 0;
        flagsVar |= GFxPathConsts::PathTypeMask;
        flagsVar |= ((EdgesIndex - 1) << GFxPathConsts::Path8EdgesCountShift) & GFxPathConsts::Path8EdgesCountMask;
        UByte edgesTypesVar = 0;
        bufVar = allocatorArg->AllocPath((LinesNum + 1) * 2 * 2 + CurvesNum * 4 * 2, 1, 2);
        bufVar[1] = (UByte)Fill0;
        bufVar[2] = (UByte)Fill1;
        bufVar[3] = (UByte)Line;

        SInt16 *buf16Var = (SInt16 *)(GFx_AlignedPtr<2>(bufVar + 4));

        *buf16Var++ = (SInt16)Ax;
        *buf16Var++ = (SInt16)Ay;

        UByte iVar, maskVar = 0x01;
        for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
        {
            if (Edges[iVar].IsCurve())
            {
                *buf16Var++ = (SInt16)Edges[iVar].Cx;
                *buf16Var++ = (SInt16)Edges[iVar].Cy;
                edgesTypesVar |= maskVar;
            }
            *buf16Var++ = (SInt16)Edges[iVar].Ax;
            *buf16Var++ = (SInt16)Edges[iVar].Ay;
        }
        flagsVar |= (edgesTypesVar << GFxPathConsts::Path8EdgeTypesShift) & GFxPathConsts::Path8EdgeTypesMask;
        bufVar[0] = flagsVar;
    }
    else
    {
        UByte flagsVar = 0;
        UInt athSizeFactorVar = 1;
        if (fillNumBitsVar <= 8)
            flagsVar |= (1 << GFxPathConsts::PathSizeShift);
        else if (fillNumBitsVar <= 16)
        {
            flagsVar |= (2 << GFxPathConsts::PathSizeShift);
            athSizeFactorVar = 2;
        }
        else
        {
            flagsVar |= (3 << GFxPathConsts::PathSizeShift);
            athSizeFactorVar = 4;
        }
        UInt bytesToAllocateVar = 0;

        UInt edgesSizeFactorVar;
        if (EdgesNumBits > 16 || EdgesIndex > 65535)
        {
            flagsVar |= GFxPathConsts::PathEdgeSizeMask;
            edgesSizeFactorVar = 4;
        }
        else
            edgesSizeFactorVar = 2;
        if (EdgesIndex < 16)
            flagsVar |= (EdgesIndex & 0xF) << GFxPathConsts::PathEdgesCountShift;
        else
            bytesToAllocateVar += edgesSizeFactorVar;

        if (EdgesNumBits <= 16)
            bytesToAllocateVar += (EdgesIndex + 15) / 16 * 2;
        else
            bytesToAllocateVar += (EdgesIndex + 31) / 32 * 4;

        bufVar = allocatorArg->AllocPath(bytesToAllocateVar + (LinesNum + 1) * 2 * edgesSizeFactorVar +
                                             CurvesNum * 4 * edgesSizeFactorVar,
                                         athSizeFactorVar, edgesSizeFactorVar);
        bufVar[0] = flagsVar;
        UByte *alignedBufVar = GFx_AlignedPtr(bufVar + 1, athSizeFactorVar);
        switch (athSizeFactorVar)
        {
        case 1:
            alignedBufVar[0] = (UByte)Fill0;
            alignedBufVar[1] = (UByte)Fill1;
            alignedBufVar[2] = (UByte)Line;
            break;
        case 2: {
            SInt16 *buf16Var = (SInt16 *)alignedBufVar;
            buf16Var[0] = (SInt16)Fill0;
            buf16Var[1] = (SInt16)Fill1;
            buf16Var[2] = (SInt16)Line;
            break;
        }
        case 4: {
            SInt32 *buf32Var = (SInt32 *)alignedBufVar;
            buf32Var[0] = (SInt32)Fill0;
            buf32Var[1] = (SInt32)Fill1;
            buf32Var[2] = (SInt32)Line;
            break;
        }
        }
        UInt bufIndexVar = 3 * athSizeFactorVar;
        if (edgesSizeFactorVar == 2)
        {
            SInt16 *buf16Var = (SInt16 *)(GFx_AlignedPtr(alignedBufVar + bufIndexVar, edgesSizeFactorVar));
            if (EdgesIndex >= 16)
                *buf16Var++ = (SInt16)EdgesIndex;

            *buf16Var++ = (SInt16)Ax;
            *buf16Var++ = (SInt16)Ay;

            SInt16 *edgeInfoVar = 0;
            UInt iVar, maskVar = 0;
            for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
            {
                if (iVar % 16 == 0)
                {

                    edgeInfoVar = buf16Var++;
                    *edgeInfoVar = 0;
                    maskVar = 1;
                }
                if (Edges[iVar].IsCurve())
                {
                    *buf16Var++ = (SInt16)Edges[iVar].Cx;
                    *buf16Var++ = (SInt16)Edges[iVar].Cy;
                    *edgeInfoVar |= maskVar;
                }
                *buf16Var++ = (SInt16)Edges[iVar].Ax;
                *buf16Var++ = (SInt16)Edges[iVar].Ay;
            }
        }
        else
        {
            SInt32 *buf32Var = (SInt32 *)(GFx_AlignedPtr(alignedBufVar + bufIndexVar, edgesSizeFactorVar));
            if (EdgesIndex >= 16)
                *buf32Var++ = (SInt32)EdgesIndex;

            *buf32Var++ = (SInt32)Ax;
            *buf32Var++ = (SInt32)Ay;

            SInt32 *edgeInfoVar = 0;
            UInt iVar, maskVar = 0;
            for (iVar = 0; iVar < EdgesIndex; ++iVar, maskVar <<= 1)
            {
                if (iVar % 32 == 0)
                {

                    edgeInfoVar = buf32Var++;
                    *edgeInfoVar = 0;
                    maskVar = 1;
                }
                if (Edges[iVar].IsCurve())
                {
                    *buf32Var++ = (SInt32)Edges[iVar].Cx;
                    *buf32Var++ = (SInt32)Edges[iVar].Cy;
                    *edgeInfoVar |= maskVar;
                }
                *buf32Var++ = (SInt32)Edges[iVar].Ax;
                *buf32Var++ = (SInt32)Edges[iVar].Ay;
            }
        }
    }
    if (bufVar && pathsInfoArg)
    {
        if (pathsInfoArg->pPaths == NULL)
        {
            pathsInfoArg->PathsPageOffset = allocatorArg->GetPageOffset(bufVar);
            pathsInfoArg->pPaths = bufVar;
        }
        if (NewShape)
            ++pathsInfoArg->ShapesCount;
        ++pathsInfoArg->PathsCount;
    }
    ResetEdges();
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
GFxShapeNoStylesDef::GFxShapeNoStylesDef(UInt ageSizeArg) :
PathAllocator(ageSizeArg)
{

}

void GFxShapeNoStylesDef::Tessellate(GFxMeshSet *meshSetArg, Float toleranceArg,
GFxDisplayContext &contextArg,
GFxScale9GridInfo* s9gArg) const
{
    TessellateImpl<GFxPathData>(meshSetArg, toleranceArg, contextArg, s9gArg);
}

bool GFxShapeNoStylesDef::DefPointTestLocal(const GPointF &ptArg,
bool testShapeArg,
const GFxCharacter* instArg) const
{
    return DefPointTestLocalImpl<GFxPathData>(ptArg, testShapeArg, instArg);
}

void GFxShapeNoStylesDef::MakeCompoundShape(GCompoundShape *csArg, Float toleranceArg) const
{
    MakeCompoundShapeImpl<GFxPathData>(csArg, toleranceArg);
}

UInt32 GFxShapeNoStylesDef::ComputeGeometryHash() const
{
    return ComputeGeometryHashImpl<GFxPathData>();
}

bool GFxShapeNoStylesDef::IsEqualGeometry(const GFxShapeCharacterDef& cmpWithArg) const
{
    return IsEqualGeometryImpl<GFxPathData>(cmpWithArg);
}

void GFxShapeNoStylesDef::ComputeBound(GRectF* rArg) const
{
    ComputeBoundImpl<GFxPathData>(rArg);
}

GFxShapeCharacterDef::PathsIterator* GFxShapeNoStylesDef::GetPathsIterator() const
{
    GFxVirtualPathIterator<GFxShapeNoStylesDef, GFxPathData>* swfIterVar =
    new GFxVirtualPathIterator<GFxShapeNoStylesDef, GFxPathData>(this);
    return swfIterVar;
}

void GFxShapeNoStylesDef::GetShapeAndPathCounts(UInt* shapesCntArg, UInt* pathsCntArg) const
{
    if (shapesCntArg)
    *shapesCntArg = Paths.ShapesCount;
    if (pathsCntArg)
    *pathsCntArg = Paths.PathsCount;
}

GFxConstShapeWithStylesDef::GFxConstShapeWithStylesDef()
{
    MaxStrokeExtent = 100.0f;
    Flags |= Flags_StylesSupport | Flags_S9GSupport;
    pCachedMeshesS9g = NULL;
    pFillStyles = NULL;
    pLineStyles = NULL;
    FillStylesNum = LineStylesNum = 0;
    RectBound = GRectF(0,0,0,0);
}

GFxConstShapeWithStylesDef::~GFxConstShapeWithStylesDef()
{
    ResetS9GCache(pCachedMeshesS9g);
    for (UInt iVar = 0; iVar < (UInt)FillStylesNum; ++iVar)
    pFillStyles[iVar].~GFxFillStyle();
    GFREE(const_cast<GFxFillStyle*>(pFillStyles));

    for (UInt iVar = 0; iVar < (UInt)LineStylesNum; ++iVar)
    pLineStyles[iVar].~GFxLineStyle();
    GFREE(const_cast<GFxLineStyle*>(pLineStyles));
}

GFxConstShapeWithStylesDef::MeshSetPtrArray* GFxConstShapeWithStylesDef::GetCachedMeshesS9G()
{
    if (!pCachedMeshesS9g)
    pCachedMeshesS9g = new MeshSetPtrArray;
    return pCachedMeshesS9g;
}

void GFxConstShapeWithStylesDef::Tessellate(GFxMeshSet *meshSetArg, Float toleranceArg,
GFxDisplayContext &contextArg,
GFxScale9GridInfo* s9gArg) const
{
    TessellateImpl<GFxSwfPathData>(meshSetArg, toleranceArg, contextArg, s9gArg, MaxStrokeExtent);
}

void GFxConstShapeWithStylesDef::PreTessellate(Float masterScaleArg, const GFxRenderConfig& configArg)
{
    PreTessellateImpl<GFxSwfPathData>(masterScaleArg, configArg, MaxStrokeExtent);
}

void GFxConstShapeWithStylesDef::Read(GFxLoadProcess* pArg, GFxTagType tagTypeArg, UInt lenInBytesArg, bool withStyleArg)
{
    GFxFillStyleArray fillStylesVar;
    GFxLineStyleArray lineStylesVar;
    GFxConstShapeNoStylesDef::Read(pArg, tagTypeArg, lenInBytesArg, withStyleArg, &fillStylesVar, &lineStylesVar);

    if (fillStylesVar.size())
    {
        GASSERT(fillStylesVar.size() < 65536);
        GASSERT(FillStylesNum == 0 && pFillStyles == NULL);
        FillStylesNum = (UInt32)fillStylesVar.size();
        GFxFillStyle* fillStylesPtrVar = (GFxFillStyle*)GALLOC(sizeof(GFxFillStyle)*FillStylesNum);
        pFillStyles = fillStylesPtrVar;
        for(UInt iVar = 0; iVar < (UInt)FillStylesNum; ++iVar)
        {
            GTL::gconstruct<GFxFillStyle>(&fillStylesPtrVar[iVar], fillStylesVar[iVar]);
        }
    }
    if (lineStylesVar.size())
    {
        GASSERT(lineStylesVar.size() < 65536);
        GASSERT(LineStylesNum == 0 && pLineStyles == NULL);
        LineStylesNum = (UInt32)lineStylesVar.size();
        GFxLineStyle* lineStylesPtrVar = (GFxLineStyle*)GALLOC(sizeof(GFxLineStyle)*LineStylesNum);
        pLineStyles = lineStylesPtrVar;
        for(UInt iVar = 0; iVar < (UInt)LineStylesNum; ++iVar)
        {
            GTL::gconstruct<GFxLineStyle>(&lineStylesPtrVar[iVar], lineStylesVar[iVar]);
        }
    }
}

void GFxShapeNoStylesDef::PreTessellate(Float masterScaleArg, const GFxRenderConfig& configArg)
{
    PreTessellateImpl<GFxPathData>(masterScaleArg, configArg);
}

GFxShapeWithStylesDef::GFxShapeWithStylesDef(UInt ageSizeArg) : GFxShapeNoStylesDef(ageSizeArg)
{
    MaxStrokeExtent = 100.0f;
    Flags |= Flags_StylesSupport | Flags_S9GSupport;
    pCachedMeshesS9g = NULL;
    RectBound = GRectF(0,0,0,0);
}

GFxShapeWithStylesDef::~GFxShapeWithStylesDef()
{
    ResetS9GCache(pCachedMeshesS9g);
}

GFxShapeWithStylesDef::MeshSetPtrArray* GFxShapeWithStylesDef::GetCachedMeshesS9G()
{
    if (!pCachedMeshesS9g)
    pCachedMeshesS9g = new MeshSetPtrArray;
    return pCachedMeshesS9g;
}

void GFxShapeWithStylesDef::SetToImage(GFxImageResource *imageArg, bool bilinearArg)
{
    SInt iwVar = imageArg->GetWidth();
    SInt ihVar = imageArg->GetHeight();
    Float widthVar = 20.0f * ((Float)iwVar);
    Float heightVar = 20.0f * ((Float)ihVar);

    FillStyles.resize(1);
    FillStyles[0].SetImageFill(bilinearArg ? GFxFill_ClippedSmoothImage : GFxFill_ClippedImage,
    imageArg, GMatrix2D());
    Flags |= Flags_TexturedFill;

    Bound.SetRect(widthVar, heightVar);
    SetRectBoundsLocal(Bound);
    SetValidBoundsFlag(true);
    MaxStrokeExtent = 0;

    PathAllocator.SetDefaultPageSize(32);
    Flags |= Flags_LocallyAllocated;

    GFxPathPacker currentPathVar;
    currentPathVar.SetFill0(0);
    currentPathVar.SetFill1(1);
    currentPathVar.SetLine(0);

    currentPathVar.SetMoveTo(0, 0);
    currentPathVar.AddLineTo(PixelsToTwips(iwVar), 0);
    currentPathVar.AddLineTo(0, PixelsToTwips(ihVar));
    currentPathVar.AddLineTo(-PixelsToTwips(iwVar), 0);
    currentPathVar.AddLineTo(0, -PixelsToTwips(ihVar));

    currentPathVar.Pack(&PathAllocator, &Paths);
}

void GFxShapeWithStylesDef::Tessellate(GFxMeshSet *meshSetArg, Float toleranceArg,
GFxDisplayContext &contextArg,
GFxScale9GridInfo* s9gArg) const
{
    TessellateImpl<GFxPathData>(meshSetArg, toleranceArg, contextArg, s9gArg, MaxStrokeExtent);
}

void GFxShapeWithStylesDef::PreTessellate(Float masterScaleArg, const GFxRenderConfig& configArg)
{
    PreTessellateImpl<GFxPathData>(masterScaleArg, configArg, MaxStrokeExtent);
}
#endif

// FUNCTION: 0x00946AB0
GFxPathData::EdgesIterator::EdgesIterator(const GFxPathData::PathsIterator &athIterArg)
{

    pPath = athIterArg.CurPathsPtr;

    EdgeIndex = 0;
    Sfactor = athIterArg.Sfactor;
    CurEdgesInfoMask = 1;
    if (!pPath)
    {
        EdgesCount = 0;
        CurEdgesInfo = 0;
        pVertices16 = 0;
        pVertices32 = 0;
        return;
    }

    UByte flagsVar = *pPath;

    if (flagsVar & GFxPathConsts::PathTypeMask)
    {
        EdgesCount = ((flagsVar & GFxPathConsts::Path8EdgesCountMask) >> GFxPathConsts::Path8EdgesCountShift) + 1;
        CurEdgesInfo = (flagsVar & GFxPathConsts::Path8EdgeTypesMask) >> GFxPathConsts::Path8EdgeTypesShift;
        pVertices16 = (const SInt16 *)(GFx_AlignedPtr<2>(pPath + 4));
        MoveX = *pVertices16++;
        MoveY = *pVertices16++;
    }
    else
    {
        UInt vertexSFactorVar = (flagsVar & GFxPathConsts::PathEdgeSizeMask) ? 4 : 2;
        UByte athSizeTypeVar = (UByte)((flagsVar & GFxPathConsts::PathSizeMask) >> GFxPathConsts::PathSizeShift);
        if (athSizeTypeVar == 0)
        {
            EdgesCount = 0;
            return;
        }
        static const UInt pathSFactorTable[] = {0, 1, 2, 4};
        const UByte *alignedVar = GFx_AlignedPtr(pPath + 1, athSizeTypeVar);
        alignedVar = GFx_AlignedPtr(alignedVar + pathSFactorTable[athSizeTypeVar] * 3, vertexSFactorVar);
        EdgesCount = (flagsVar & GFxPathConsts::PathEdgesCountMask) >> GFxPathConsts::PathEdgesCountShift;
        if (vertexSFactorVar == 2)
        {
            pVertices16 = (const SInt16 *)(alignedVar);
            if (EdgesCount == 0)
                EdgesCount = (UInt16)(*pVertices16++);
            GASSERT(EdgesCount > 0);
            MoveX = *pVertices16++;
            MoveY = *pVertices16++;
            CurEdgesInfo = (UInt16)(*pVertices16++);

            pVertices32 = 0;
        }
        else
        {
            pVertices32 = (const SInt32 *)(alignedVar);
            if (EdgesCount == 0)
                EdgesCount = (UInt32)(*pVertices32++);
            GASSERT(EdgesCount > 0);
            MoveX = *pVertices32++;
            MoveY = *pVertices32++;
            CurEdgesInfo = (UInt32)(*pVertices32++);

            pVertices16 = 0;
        }
    }
    GASSERT(EdgesCount < (1UL << 31));
}

// FUNCTION: 0x00946C10
void GFxPathData::PathsIterator::GetStyles(UInt *fill0Arg, UInt *fill1Arg, UInt *lineArg) const
{
    UByte flagsVar = *CurPathsPtr;
    if (flagsVar & GFxPathConsts::PathTypeMask ||
        (flagsVar & GFxPathConsts::PathSizeMask) == (1 << GFxPathConsts::PathSizeShift))
    {
        const UByte *trVar = CurPathsPtr + 1;
        *fill0Arg = *trVar++;
        *fill1Arg = *trVar++;
        *lineArg = *trVar;
    }
    else if (!IsNewShape())
    {
        if ((flagsVar & GFxPathConsts::PathSizeMask) == (2 << GFxPathConsts::PathSizeShift))
        {
            const UInt16 *tr16Var = (const UInt16 *)GFx_AlignedPtr<2>(CurPathsPtr + 1);
            *fill0Arg = *tr16Var++;
            *fill1Arg = *tr16Var++;
            *lineArg = *tr16Var;
        }
        else
        {
            const UInt32 *tr32Var = (const UInt32 *)GFx_AlignedPtr<4>(CurPathsPtr + 1);
            *fill0Arg = *tr32Var++;
            *fill1Arg = *tr32Var++;
            *lineArg = *tr32Var;
        }
    }
    else
        GASSERT(0);
}

// FUNCTION: 0x00946CB0
void GFxPathData::PathsIterator::AdvanceBy(const EdgesIterator &edgeItArg)
{
    if (edgeItArg.IsFinished())
    {
        CurPathsPtr =
            (edgeItArg.pVertices16) ? (const UByte *)edgeItArg.pVertices16 : (const UByte *)edgeItArg.pVertices32;
        ++CurIndex;
        CheckPage();
    }
}

// FUNCTION: 0x00946CF0
void GFxPathData::PathsIterator::SkipComplex()
{
    UInt32 edgesCountVar, curEdgesInfoVar = 0;
    UInt32 curEdgesInfoMaskVar = 1;
    UByte flagsVar = *CurPathsPtr;
    const SInt16 *vertices16Var = 0;
    const SInt32 *vertices32Var = 0;

    if (flagsVar & GFxPathConsts::PathTypeMask)
    {
        edgesCountVar = ((flagsVar & GFxPathConsts::Path8EdgesCountMask) >> GFxPathConsts::Path8EdgesCountShift) + 1;
        curEdgesInfoVar = (flagsVar & GFxPathConsts::Path8EdgeTypesMask) >> GFxPathConsts::Path8EdgeTypesShift;
        vertices16Var = (const SInt16 *)(GFx_AlignedPtr<2>(CurPathsPtr + 4));

        vertices16Var += 2;
    }
    else
    {
        UInt vertexSFactorVar = (flagsVar & GFxPathConsts::PathEdgeSizeMask) ? 4 : 2;
        UByte athSizeTypeVar = (UByte)((flagsVar & GFxPathConsts::PathSizeMask) >> GFxPathConsts::PathSizeShift);
        if (athSizeTypeVar == 0)
        {
            edgesCountVar = 0;
            ++CurPathsPtr;
            return;
        }
        static const UInt pathSFactorTable[] = {0, 1, 2, 4};
        const UByte *alignedVar = GFx_AlignedPtr(CurPathsPtr + 1, athSizeTypeVar);
        alignedVar = GFx_AlignedPtr(alignedVar + pathSFactorTable[athSizeTypeVar] * 3, vertexSFactorVar);
        edgesCountVar = (flagsVar & GFxPathConsts::PathEdgesCountMask) >> GFxPathConsts::PathEdgesCountShift;
        if (vertexSFactorVar == 2)
        {
            vertices16Var = (const SInt16 *)(alignedVar);
            if (edgesCountVar == 0)
                edgesCountVar = (UInt16)(*vertices16Var++);
            GASSERT(edgesCountVar > 0);

            vertices16Var += 2;
            curEdgesInfoVar = (UInt16)(*vertices16Var++);
        }
        else
        {
            vertices32Var = (const SInt32 *)(alignedVar);
            if (edgesCountVar == 0)
                edgesCountVar = (UInt32)(*vertices32Var++);
            GASSERT(edgesCountVar > 0);

            vertices32Var += 2;
            curEdgesInfoVar = (UInt32)(*vertices32Var++);
        }
    }

    if (vertices16Var)
    {
        for (UInt iVar = 0; iVar < edgesCountVar; ++iVar)
        {
            if (curEdgesInfoMaskVar > 0x8000)
            {
                curEdgesInfoVar = *vertices16Var++;
                curEdgesInfoMaskVar = 1;
            }
            if (curEdgesInfoVar & curEdgesInfoMaskVar)
            {

                vertices16Var += 4;
            }
            else
            {

                vertices16Var += 2;
            }
            curEdgesInfoMaskVar <<= 1;
        }
        CurPathsPtr = (const UByte *)vertices16Var;
    }
    else
    {
        GASSERT(vertices32Var);
        for (UInt iVar = 0; iVar < edgesCountVar; ++iVar)
        {
            if ((curEdgesInfoMaskVar & 0xFFFFFFFFu) == 0)
            {
                curEdgesInfoVar = *vertices16Var++;
                curEdgesInfoMaskVar = 1;
            }
            if (curEdgesInfoVar & curEdgesInfoMaskVar)
            {

                vertices32Var += 4;
            }
            else
            {

                vertices32Var += 2;
            }
            curEdgesInfoMaskVar <<= 1;
        }
        CurPathsPtr = (const UByte *)vertices32Var;
    }
}

// The classes below are the older SDK layout (GFxShapeCharacterDef with 27
// slots, GFxConstShapeNoStylesDef, ...); the exe's are GFxShapeBase and its
// derived classes, GFxShapeCharacterDef being a resource wrapping a
// GFxShapeWithStyles. Kept for the decompilation of those functions, not
// compiled.
#if 0
GFxPathData::PathsIterator::PathsIterator(const GFxShapeCharacterDef* defArg) :
pShapeDef(static_cast<const GFxShapeNoStylesDef*>(defArg)),
CurPathsPtr(pShapeDef->GetNativePathData()->pPaths), Paths(*pShapeDef->GetNativePathData()),
CurIndex(0), Count(pShapeDef->GetNativePathData()->PathsCount),
Sfactor((defArg->GetFlags() & GFxShapeCharacterDef::Flags_Sfactor20) ? 1.0f/20.0f : 1.0f)
{
}
#endif

// FUNCTION: 0x0094A320
void GFxPathData::PathsIterator::AddForTessellation(GCompoundShape *csArg)
{
    EdgesIterator itVar = GetEdgesIterator();

    Float axVar, ayVar;
    itVar.GetMoveXY(&axVar, &ayVar);
    UInt fill0Var, fill1Var, lineVar;
    GetStyles(&fill0Var, &fill1Var, &lineVar);
    csArg->BeginPath(fill0Var - 1, fill1Var - 1, lineVar - 1, axVar, ayVar);

    EdgesIterator::Edge edgeVar;
    while (!itVar.IsFinished())
    {
        itVar.GetEdge(&edgeVar);
        if (edgeVar.Curve)
            csArg->AddCurve(edgeVar.Cx, edgeVar.Cy, edgeVar.Ax, edgeVar.Ay);
        else
            csArg->AddVertex(edgeVar.Ax, edgeVar.Ay);
    }
    AdvanceBy(itVar);
}

void GFxPathPacker::SetMoveTo(SInt xArg, SInt yArg, UInt numBitsArg)
{
    Ax = Ex = xArg;
    Ay = Ey = yArg;
    if (numBitsArg > EdgesNumBits)
        EdgesNumBits = (UByte)numBitsArg;
    else if (numBitsArg == 0)
        EdgesNumBits = GTL::gmax(GFx_BitCountSInt(xArg, yArg), EdgesNumBits);
}

void GFxPathPacker::AddLineTo(SInt xArg, SInt yArg, UInt numBitsArg)
{
    Edge eVar(xArg, yArg);
    if (EdgesIndex < Edges.size())
        Edges[EdgesIndex] = eVar;
    else
        Edges.push_back(eVar);
    ++EdgesIndex;
    ++LinesNum;
    if (numBitsArg > EdgesNumBits)
        EdgesNumBits = (UByte)numBitsArg;
    else if (numBitsArg == 0)
        EdgesNumBits = GTL::gmax(GFx_BitCountSInt(xArg, yArg), EdgesNumBits);
    Ex += xArg;
    Ey += yArg;
}

void GFxPathPacker::AddCurve(SInt cxArg, SInt cyArg, SInt axArg, SInt ayArg, UInt numBitsArg)
{
    Edge eVar(cxArg, cyArg, axArg, ayArg);
    if (EdgesIndex < Edges.size())
        Edges[EdgesIndex] = eVar;
    else
        Edges.push_back(eVar);
    ++EdgesIndex;
    ++CurvesNum;
    if (numBitsArg > EdgesNumBits)
        EdgesNumBits = (UByte)numBitsArg;
    else if (numBitsArg == 0)
        EdgesNumBits = GTL::gmax(GFx_BitCountSInt(cxArg, cyArg, axArg, ayArg), EdgesNumBits);
    Ex += cxArg + axArg;
    Ey += cyArg + ayArg;
}

// FUNCTION: 0x0094C290
void GFxPathPacker::LineToAbs(SInt xArg, SInt yArg)
{
    AddLineTo(xArg - Ex, yArg - Ey, 0);
}

// FUNCTION: 0x0094C2B0
void GFxPathPacker::CurveToAbs(SInt cxArg, SInt cyArg, SInt axArg, SInt ayArg)
{
    AddCurve(cxArg - Ex, cyArg - Ey, axArg - cxArg, ayArg - cyArg, 0);
}

// FUNCTION: 0x0094C2E0
void GFxPathPacker::ClosePath()
{
    if (Ex != Ax || Ey != Ay)
    {
        LineToAbs(Ax, Ay);
    }
}

// FUNCTION: 0x0094CA60
GFxPathPacker::GFxPathPacker()
{
    Reset();
}

// Initializes the resource and builds its rectangular outline.
// From src/ThirdParty_Scaleform/0x0094CF30_FUN_0094CF30.cpp
// FUNCTION: 0x0094CF30
void GFxShapeWithStyles::SetToImage(GFxImageResource *pimageRes, bool smoothed)
{
    int width = (int)pimageRes->GetWidth();
    int height = (int)pimageRes->GetHeight();

    FillStyles.resize(1);
    GMatrix2D matrix;
    FillStyles[0].SetImageFill(smoothed ? GFxFill_ClippedSmoothImage : GFxFill_ClippedImage, pimageRes, matrix);

    GRectF *r = &Bound;
    Flags2C |= Flags_TexturedFill;
    r->Left = 0.0f;
    r->Top = 0.0f;
    r->Right = Float(width * 20.0);
    r->Bottom = Float(height * 20.0);
    SetRectBoundsLocal(*r);
    SetValidBoundsFlag(true);
    MaxStrokeExtent = 0.0f;

    StyleAllocator.SetDefaultPageSize(32);
    Flags2C |= Flags_LocallyAllocated;

    GFxPathPacker path;
    path.SetFill0(0);
    path.SetFill1(1);
    path.SetLine(0);
    path.SetMoveTo(0, 0);
    int w = PixelsToTwips<int>(int(width));
    path.AddLineTo(w, 0);
    int h = PixelsToTwips<int>(int(height));
    path.AddLineTo(0, h);
    path.AddLineTo(-w, 0);
    path.AddLineTo(0, -h);
    path.Pack(&StyleAllocator, &Paths);
}

#if 0

template<class Container>
static void GFx_DumpFillStyles(FILE* fd, const Container& s)
{
    unsigned i;
    for(i = 0; i < s.size(); i++)
    {
        fprintf(fd, "Fill %d %d %d %d %d\n",
        i,
        s[i].GetColor().GetRed(),
        s[i].GetColor().GetGreen(),
        s[i].GetColor().GetBlue(),
        s[i].GetColor().GetAlpha());
    }
}

template<class Container>
static void GFx_DumpLineStyles(FILE* fd, const Container& s)
{
    unsigned i;
    for(i = 0; i < s.size(); i++)
    {
        fprintf(fd, "Stroke %d %d.0 %u %d %d %d %d\n",
        i,
        s[i].GetWidth(),
        s[i].GetStyle(),
        s[i].GetColor().GetRed(),
        s[i].GetColor().GetGreen(),
        s[i].GetColor().GetBlue(),
        s[i].GetColor().GetAlpha());
    }
}

#endif
