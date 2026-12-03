// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxRandom.h"
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxShapeWithStyles.h"
#include "gfx/GFxConstShapeNoStyles.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxRenderConfig.h"
#include "gfx/GCompoundShape.h"
#include "gfx/GStd.h"
#include <stdlib.h>
#include <string.h>
#include <new>

extern bool __fastcall FUN_0094ACA0(const GFxConstShapeNoStyles *self, void *, GFxSwfPathData::PathsIterator &it,
                                    const GFxScale9GridInfo *s9g, Float x, Float y);
extern bool __fastcall FUN_0094B2E0(const GFxShapeBase *self, void *, GFxPathData::PathsIterator &it,
                                    const GFxScale9GridInfo *s9g, Float x, Float y);
extern void __fastcall FUN_00945E10(GFxPathData::PathsIterator *it, void *, const GFxShapeBase *shape);
extern void __fastcall FUN_00945E70(GFxPathData::PathsIterator *it);
extern void __fastcall FUN_00946CF0(GFxPathData::PathsIterator *it);
extern bool __fastcall FUN_0097B2A0(const GFxCharacter *ch, void *, Float x, Float y);

typedef bool(__thiscall *CheckPointTestCacheFn)(const GFxCharacter *, Float, Float);
typedef bool(__thiscall *PointInShapeSwfFn)(const GFxConstShapeNoStyles *, GFxSwfPathData::PathsIterator &,
                                            const GFxScale9GridInfo *, Float, Float);
typedef bool(__thiscall *PointInShapePathDataFn)(const GFxShapeBase *, GFxPathData::PathsIterator &,
                                                 const GFxScale9GridInfo *, Float, Float);
typedef void(__thiscall *InitPathIterFn)(GFxPathData::PathsIterator *, const GFxShapeBase *);
typedef void(__thiscall *PathsIterVoidFn)(GFxPathData::PathsIterator *);

// FUNCTION: 0x00931890
UInt32 GAS_GetRandomNumber(GFxMovieRoot *proot)
{
    struct StringData
    {
        UPInt Size;
        UPInt BuffSize;
        volatile SInt32 RefCount;
        char Data[1];
    };
    struct TestStream : public GFxState
    {
        UInt32 TestStatus;
        virtual void GetParameter(const char *paramName, GFxString *pstr) = 0;
        virtual void SetParameter(const char *paramName, const char *pstr) = 0;
    };
    char buf[64];
    TestStream *ts = static_cast<TestStream *>(proot->GetStateAddRef(static_cast<GFxState::StateType>(32)));
    if (ts)
    {
        ts->Release();
        if (!ts->TestStatus)
        {
            UInt32 res = GFxRandom::NextRandom();
            gfc_sprintf(buf, sizeof(buf), "%d", res);
            ts->SetParameter("random", buf);
            return res;
        }
        StringData *strData;
        ::new (&strData) GFxString();
        ts->GetParameter("random", reinterpret_cast<GFxString *>(&strData));
        UInt32 res = strtoul(strData->Data, NULL, 10);
        StringData *ptr = strData;
        if (GAtomicOps<SInt32>::ExchangeAdd_NoSync(&ptr->RefCount, -1) - 1)
            return res;
        GFREE(ptr);
        return res;
    }
    return GFxRandom::NextRandom();
}

// FUNCTION: 0x00947B00
bool GFxConstShapeNoStyles::FUN_00947B00(const GFxShapeBase *other) const
{
    struct EdgeIterView
    {
        GFxSwfPathData::PathsIterator *pPathIter;
        UInt EdgeIndex;
        __forceinline bool IsEdge() const
        {
            if (pPathIter->Record == GFxSwfPathData::PathsIterator::Rec_EndOfShape)
                return false;
            if ((pPathIter->Record & GFxSwfPathData::PathsIterator::Rec_EdgeMask) == 0)
                return false;
            return true;
        }
    };
    UInt a = 0, b = 0;
    vf18(&a, &b);
    UInt c = 0, d = 0;
    other->vf18(&c, &d);
    if (a != c || b != d)
        return false;
    GFxSwfPathData::PathsIterator x(this), y(other);
    while (!x.IsFinished())
    {
        if (y.IsFinished())
            return false;
        UInt k[3], l[3];
        x.GetStyles(&k[0], &k[1], &k[2]);
        y.GetStyles(&l[0], &l[1], &l[2]);
        if (memcmp(k, l, sizeof(k)))
            return false;
        EdgeIterView qv, pv;
        GFxSwfPathData::EdgesIterator &p = *reinterpret_cast<GFxSwfPathData::EdgesIterator *>(&pv);
        GFxSwfPathData::EdgesIterator &q = *reinterpret_cast<GFxSwfPathData::EdgesIterator *>(&qv);
        ::new (&p) GFxSwfPathData::EdgesIterator(x);
        ::new (&q) GFxSwfPathData::EdgesIterator(y);
        Float a1, a2, b1, b2;
        p.GetMoveXY(&a1, &a2);
        q.GetMoveXY(&b1, &b2);
        if (a1 != b1 || a2 != b2)
            return false;
        if (p.GetEdgesCount() != q.GetEdgesCount())
            return false;
        while (pv.IsEdge())
        {
            if (!qv.IsEdge())
                return false;
            GFxSwfPathData::EdgesIterator::PlainEdge mm, nn;
            p.GetPlainEdge(&mm);
            q.GetPlainEdge(&nn);
            if (mm.Size != nn.Size || memcmp(mm.Data, nn.Data, mm.Size * sizeof(SInt32)))
                return false;
        }
    }
    return true;
}

inline __declspec(noinline) void GFxSwfPathData::EdgesIterator::GetMoveXY(Float *px, Float *py)
{
    *px = (Float)pPathIter->MoveX;
    *py = (Float)pPathIter->MoveY;
    if (pPathIter->PathFlags & 0x80)
    {
        *px *= pPathIter->Sfactor;
        *py *= pPathIter->Sfactor;
    }
}

static __forceinline Float MinF(Float a, Float b)
{
    return a < b ? a : b;
}
static __forceinline Float MaxF(Float a, Float b)
{
    return a > b ? a : b;
}
static __forceinline void IncludePoint(GRectF *bounds, Float x, Float y)
{
    bounds->Left = MinF(bounds->Left, x);
    bounds->Top = MinF(bounds->Top, y);
    bounds->Right = MaxF(bounds->Right, x);
    bounds->Bottom = MaxF(bounds->Bottom, y);
}
static __forceinline Float Extremum(Float start, Float control, Float end)
{
    Float denominator = (Float)(2.0 * control - start - end);
    return denominator == 0.0f ? -1.0f : (control - start) / denominator;
}
static __forceinline Float Lerp(Float start, Float end, Float t)
{
    return start + (end - start) * t;
}

static __forceinline void BoundPath(GRectF *bounds, GFxSwfPathData::PathsIterator &path)
{
    GFxSwfPathData::EdgesIterator::Edge edge;
    GFxSwfPathData::EdgesIterator reader(path);

    Float x, y;
    reader.GetMoveXY(&x, &y);
    IncludePoint(bounds, x, y);
    while (!reader.IsFinished())
    {
        reader.GetEdge(&edge, false);
        if (edge.Curve)
        {
            Float t = Extremum(x, edge.Cx, edge.Ax);
            if (t > 0.0f && t < 1.0f)
            {
                Float curveX = Lerp(x, edge.Cx, t);
                Float curveY = Lerp(y, edge.Cy, t);
                curveX = Lerp(curveX, Lerp(edge.Cx, edge.Ax, t), t);
                curveY = Lerp(curveY, Lerp(edge.Cy, edge.Ay, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
            t = Extremum(y, edge.Cy, edge.Ay);
            if (t > 0.0f && t < 1.0f)
            {
                Float curveX = Lerp(x, edge.Cx, t);
                Float curveY = Lerp(y, edge.Cy, t);
                curveX = Lerp(curveX, Lerp(edge.Cx, edge.Ax, t), t);
                curveY = Lerp(curveY, Lerp(edge.Cy, edge.Ay, t), t);
                IncludePoint(bounds, curveX, curveY);
            }
        }
        IncludePoint(bounds, edge.Ax, edge.Ay);
        x = edge.Ax;
        y = edge.Ay;
    }
}

// FUNCTION: 0x00948F80
void GFxConstShapeNoStyles::FUN_00948F80(GRectF *out) const
{
    out->Left = 10000000000.0f;
    out->Top = 10000000000.0f;
    out->Right = -10000000000.0f;
    out->Bottom = -10000000000.0f;
    __declspec(align(8)) GFxSwfPathData::PathsIterator path(this);
    while (!path.IsFinished())
    {
        if (path.IsNewShape())
            path.ReadNextEdge();
        else
            BoundPath(out, path);
    }
}

// FUNCTION: 0x0094A210
void GFxSwfPathData::PathsIterator::AddForTessellation(GCompoundShape *cs)
{
    EdgesIterator reader(*this);
    Float x, y;
    EdgesIterator::Edge edge;
    reader.GetMoveXY(&x, &y);
    cs->BeginPath((int)Fill0 - 1, (int)Fill1 - 1, (int)Line - 1, x, y);
    while (!reader.IsFinished())
    {
        reader.GetEdge(&edge, false);
        if (edge.Curve)
            cs->AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
        else
            cs->AddVertex(edge.Ax, edge.Ay);
    }
}

// FUNCTION: 0x0094A640
void GFxShapeNoStyles::FUN_0094A640(GFxMeshSet *mesh, Float tolerance, GFxDisplayContext &ctx, GFxScale9GridInfo *s9g,
                                    Float margin) const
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
    GFxPathData::PathsIterator reader(this);
    UInt end = reader.Count;
    while (reader.CurIndex < end)
    {
        if (reader.IsNewShape())
        {
            const_cast<GFxShapeNoStyles *>(this)->FUN_009489C0(mesh, &cs, ctx, s9g);
            cs.RemoveAll();
            if (reader.CurIndex >= end)
                break;
            if (reader.IsNewShape())
                ++reader.CurPathsPtr;
            else
                reader.SkipComplex();
            ++reader.CurIndex;
            reader.CheckPage();
        }
        else
        {
            reader.AddForTessellation(&cs);
        }
        end = reader.Count;
    }
    const_cast<GFxShapeNoStyles *>(this)->FUN_009489C0(mesh, &cs, ctx, s9g);
    if (s9g && s9g->ImgAdjustments.size())
    {
        s9g->ComputeImgAdjustMatrices();
        mesh->SetImgAdjustMatrices(s9g->ImgAdjustments);
    }
}

// FUNCTION: 0x0094A7D0
void GFxShapeNoStyles::FUN_0094A7D0(GCompoundShape *cs, Float tolerance) const
{
    cs->RemoveAll();
    cs->SetCurveTolerance(tolerance);
    cs->SetNonZeroFill((Flags2C & 8) != 0);
    GFxPathData::PathsIterator it(this);
    while (!it.IsFinished())
        it.AddForTessellation(cs);
}

// FUNCTION: 0x0094A830
void GFxShapeWithStyles::FUN_0094A830(Float scale, const GFxRenderConfig &config, Float maxStroke)
{
    bool useEdgeAA;
    UInt key;
    struct
    {
        Float tolerance;
        UInt fillStylesNum;
        Float temp;
    } locals;
    if (config.IsUsingEdgeAA() && (config.IsEdgeAATextured() || !HasTexturedFill()))
    {
        useEdgeAA = true;
        locals.temp = (Float)(scale * 0.8410000205039978);
        locals.temp = locals.temp * locals.temp;
        key = (*(UInt *)&locals.temp >> 23) & 255;
    }
    else
    {
        useEdgeAA = false;
        locals.temp = scale;
        key = (*(UInt *)&locals.temp >> 24) & 127;
    }
    locals.temp = (Float)(20.0 / scale);
    PreTessellatedScaleKey = key;
    locals.tolerance = (Float)(locals.temp * 0.75 * config.GetMaxCurvePixelError());
    GFxMeshSet *mesh = new GFxMeshSet(locals.temp, locals.tolerance, !useEdgeAA, false);
    GCompoundShape cs;
    cs.SetCurveTolerance(locals.tolerance);
    cs.SetNonZeroFill((Flags2C & 8) != 0);
    if (Flags2C & Flags_ValidBounds)
        mesh->SetShapeBounds(Bound, maxStroke);

    struct IterBuf
    {
        const GFxShapeNoStyles *pShapeDef;
        const UByte *CurPathsPtr;
        const UByte *pPaths;
        UInt PathsCount;
        UInt ShapesCount;
        UInt16 PageOffset;
        UInt CurIndex;
        UInt Count;
        Float Sfactor;
    } iterStorage;
    GFxPathData::PathsIterator &reader = *reinterpret_cast<GFxPathData::PathsIterator *>(&iterStorage);
    reinterpret_cast<InitPathIterFn>(FUN_00945E10)(&reader, this);

    locals.fillStylesNum = 0;
    const GFxFillStyle *pfillStyles = vf10_00944580(&locals.fillStylesNum);
    UInt end = iterStorage.Count;
    while (iterStorage.CurIndex < end)
    {
        if (reader.IsNewShape())
        {
            locals.temp = (Float)(locals.tolerance * 0.25);
            cs.RemoveShortSegments(locals.temp);
            mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
            cs.RemoveAll();
            if (iterStorage.CurIndex >= end)
                break;
            if (reader.IsNewShape())
                ++iterStorage.CurPathsPtr;
            else
                reinterpret_cast<PathsIterVoidFn>(FUN_00946CF0)(&reader);
            ++iterStorage.CurIndex;
            reinterpret_cast<PathsIterVoidFn>(FUN_00945E70)(&reader);
        }
        else
        {
            reader.AddForTessellation(&cs);
        }
        end = iterStorage.Count;
    }
    locals.temp = (Float)(locals.tolerance * 0.25);
    cs.RemoveShortSegments(locals.temp);
    mesh->AddTessellatedShape(cs, pfillStyles, locals.fillStylesNum, NULL, config);
    CachedMeshes[PreTessellatedScaleKey] = mesh;
}

// FUNCTION: 0x0094C540
bool GFxConstShapeNoStyles::FUN_0094C540(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    struct CharAccess : public GFxCharacter
    {
        __forceinline bool GetCachedHit() const
        {
            struct Bits
            {
                UInt8 a : 3;
                UInt8 cached : 1;
            };
            return reinterpret_cast<const Bits *>(&Flags)->cached;
        }
        __forceinline void SaveCache(Float x, Float y, bool hit)
        {
            SetPointTestCache(x, y, hit);
        }
    };
    GFxScale9GridInfo *s9g = NULL;
    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = pinst->GetScale9GridInfo(1.0f);
        if (s9g)
            s9g->Compute();
    }
    GRectF r = Bound;
    if (!(Flags2C & Flags_ValidBounds))
        ComputeBound(&r);
    if (s9g)
        r = s9g->AdjustBounds(r);
    if (!r.Contains(pt))
    {
        if (s9g)
            s9g->Release();
        return false;
    }
    if (!testShape)
    {
        if (s9g)
            s9g->Release();
        return true;
    }
    if (pinst && !s9g && reinterpret_cast<CheckPointTestCacheFn>(FUN_0097B2A0)(pinst, pt.x, pt.y))
        return static_cast<const CharAccess *>(pinst)->GetCachedHit();
    GFxSwfPathData::PathsIterator it(this);
    bool result = reinterpret_cast<PointInShapeSwfFn>(FUN_0094ACA0)(this, it, s9g, pt.x, pt.y);
    if (pinst)
        const_cast<CharAccess *>(static_cast<const CharAccess *>(pinst))->SaveCache(pt.x, pt.y, result);
    if (s9g)
        s9g->Release();
    return result;
}

// FUNCTION: 0x0094C720
bool GFxShapeNoStyles::FUN_0094C720(const GPointF &pt, bool testShape, const GFxCharacter *pinst) const
{
    struct CharAccess : public GFxCharacter
    {
        __forceinline bool GetCachedHit() const
        {
            struct Bits
            {
                UInt8 a : 3;
                UInt8 cached : 1;
            };
            return reinterpret_cast<const Bits *>(&Flags)->cached;
        }
        __forceinline void SaveCache(Float x, Float y, bool hit)
        {
            SetPointTestCache(x, y, hit);
        }
    };
    GFxScale9GridInfo *s9g = NULL;
    if (pinst && pinst->DoesScale9GridExist())
    {
        s9g = pinst->GetScale9GridInfo(1.0f);
        if (s9g)
            s9g->Compute();
    }
    GRectF r = Bound;
    if (!(Flags2C & Flags_ValidBounds))
        ComputeBound(&r);
    if (s9g)
        r = s9g->AdjustBounds(r);
    if (!r.Contains(pt))
    {
        if (s9g)
            s9g->Release();
        return false;
    }
    if (!testShape)
    {
        if (s9g)
            s9g->Release();
        return true;
    }
    if (pinst && !s9g && reinterpret_cast<CheckPointTestCacheFn>(FUN_0097B2A0)(pinst, pt.x, pt.y))
        return static_cast<const CharAccess *>(pinst)->GetCachedHit();
    GFxPathData::PathsIterator it(this);
    bool result = reinterpret_cast<PointInShapePathDataFn>(FUN_0094B2E0)(this, it, s9g, pt.x, pt.y);
    if (pinst)
        const_cast<CharAccess *>(static_cast<const CharAccess *>(pinst))->SaveCache(pt.x, pt.y, result);
    if (s9g)
        s9g->Release();
    return result;
}
