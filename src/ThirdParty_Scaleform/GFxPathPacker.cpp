// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxShape.h"
#include "gfx/GFxShapeBase.h"
#include "gfx/GFxShapeNoStyles.h"
#include "gfx/GFxConstShapeWithStyles.h"
#include "gfx/GFxMesh.h"
#include "gfx/GFxScale9Grid.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxValue.h"
#include "gfx/GFunctions.h"
#include "gfx/GStroker.h"
#include "gfx/GCompoundShape.h"
#include <new>

extern bool FUN_00945FE0(float x0, float y0, float x1, float y1, float x2, float y2, float x, float y);

static __forceinline UInt SignedCoordinateBits(SInt value)
{
    return value == 0 ? 0 : (UInt(GTL::gabs(value)) << 1);
}

static __forceinline UByte GFx_BitCountSInt(SInt x, SInt y)
{
    return GBitsUtil::BitCount32(SignedCoordinateBits(x) | SignedCoordinateBits(y));
}

// FUNCTION: 0x0093D7E0
bool GASEnvironment::GetVariable(const GASString &varname, GASValue *presult,
                                 const GTL::garray<GASWithStackEntry> *pwithStack, GFxASCharacter **ppnewTarget,
                                 GASValue *powner, UInt excludeFlags) const
{
    bool result;
    {
        GetVarParams params;
        params.pVarName = &varname;
        params.pResult = presult;
        params.pWithStack = pwithStack;
        params.ppLastTarget = ppnewTarget;
        params.pOwner = powner;
        params.ExcludeFlags = excludeFlags;
        result = GetVariable(&params);
    }
    if (result && presult->IsProperty())
    {
        GASObjectInterface *pthisObj = NULL;
        GPtr<GFxASCharacter> pthisChar;
        GASValue thisVal;
        GetVarParams params;
        params.pVarName = &GetBuiltin(GASBuiltin_this);
        params.pResult = &thisVal;
        params.pWithStack = pwithStack;
        params.ppLastTarget = NULL;
        params.pOwner = NULL;
        params.ExcludeFlags = 0;
        if (GetVariableRaw(&params))
        {
            pthisObj = thisVal.ToObject(this);
            pthisChar = thisVal.ToASCharacter(this);
        }
        else
            pthisChar = Target;
        presult->GetPropertyValue(const_cast<GASEnvironment *>(this),
                                  pthisChar ? static_cast<GASObjectInterface *>(pthisChar.GetPtr()) : pthisObj,
                                  presult);
    }
    else if (presult->IsResolveHandler())
    {
        GASObjectInterface *pthisObj = NULL;
        GPtr<GFxASCharacter> pthisChar;
        GASValue thisVal;
        if (GetVariable(GetBuiltin(GASBuiltin_this), &thisVal, pwithStack))
        {
            pthisObj = thisVal.ToObject(this);
            pthisChar = thisVal.ToASCharacter(this);
        }
        else
            pthisChar = Target;
        GASFunctionRef resolveHandler = presult->ToResolveHandler();
        GASEnvironment *env = const_cast<GASEnvironment *>(this);
        env->Push(varname);
        presult->SetUndefined();
        {
            GASFnCall fn(presult, pthisChar ? static_cast<GASObjectInterface *>(pthisChar.GetPtr()) : pthisObj, env, 1,
                         env->GetTopIndex());
            resolveHandler.Invoke(fn);
        }
        env->Drop1();
    }
    return result;
}

// FUNCTION: 0x00946840
void GFxPathPacker::SetMoveTo(SInt xArg, SInt yArg, UInt numBitsArg)
{
    Ax = Ex = xArg;
    Ay = Ey = yArg;
    if (numBitsArg > EdgesNumBits)
        EdgesNumBits = (UByte)numBitsArg;
    else if (numBitsArg == 0)
        EdgesNumBits = GTL::gmax(GFx_BitCountSInt(xArg, yArg), EdgesNumBits);
}

inline __declspec(noinline) void GFxPathData::PathsIterator::GetStyles(UInt *fill0Arg, UInt *fill1Arg,
                                                                       UInt *lineArg) const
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
            const UInt16 *tr16Var = (const UInt16 *)(((UPInt)(CurPathsPtr + 2)) & ~(UPInt)1);
            *fill0Arg = *tr16Var++;
            *fill1Arg = *tr16Var++;
            *lineArg = *tr16Var;
        }
        else
        {
            const UInt32 *tr32Var = (const UInt32 *)(((UPInt)(CurPathsPtr + 4)) & ~(UPInt)3);
            *fill0Arg = *tr32Var++;
            *fill1Arg = *tr32Var++;
            *lineArg = *tr32Var;
        }
    }
    else
        GASSERT(0);
}

// FUNCTION: 0x0094B2E0
bool GFxShapeNoStyles::PointTestLocalImpl(GFxPathData::PathsIterator &it, const GFxScale9GridInfo *s9g, Float x,
                                          Float y) const
{
    UInt lineStylesNum = 0;
    const GFxLineStyle *plineStyles = vf11_00944580(&lineStylesNum);
    bool hasStrokes = lineStylesNum != 0 && (Flags2C & 0x40) != 0;

    GStroker stroker;
    GCompoundShape cs;
    GCompoundShape strokeShape;

    cs.SetCurveTolerance(20.0f);
    strokeShape.SetCurveTolerance(cs.GetCurveTolerance());

    int styleCount = 0;
    while (!it.IsFinished())
    {
        if (it.IsNewShape())
        {
            if (styleCount)
                return true;
            it.Skip();
            styleCount = 0;
        }
        else
        {
            UInt fill0, fill1, line;
            it.GetStyles(&fill0, &fill1, &line);
            UInt b = fill1, a = fill0;
            if (!(line > 0) && ((!a) == (!b)))
            {
                it.SkipComplex();
            }
            else
            {
                GFxPathData::EdgesIterator edgeIt = it.GetEdgesIterator();
                Float ay, ax;
                edgeIt.GetMoveXY(&ax, &ay);
                if (s9g)
                    s9g->Transform(&ax, &ay);
                if (hasStrokes && line > 0)
                    cs.BeginPath(-1, -1, (int)line - 1, ax, ay);

                while (!edgeIt.IsFinished())
                {
                    GFxPathData::EdgesIterator::Edge edge;
                    edgeIt.GetEdge(&edge, false);
                    if (s9g)
                        s9g->Transform(&edge.Ax, &edge.Ay);

                    Float x1 = ax, y1 = ay, x2 = edge.Ax, y2 = edge.Ay;
                    if (edge.Ay < ay)
                    {
                        x1 = edge.Ax;
                        x2 = ax;
                        y1 = edge.Ay;
                        y2 = ay;
                    }

                    if (edge.Curve)
                    {
                        if (s9g)
                            s9g->Transform(&edge.Cx, &edge.Cy);
                        if (((!a) != (!b)) && FUN_00945FE0(x1, y1, edge.Cx, edge.Cy, x2, y2, x, y))
                            styleCount ^= 1;
                    }
                    else if (((!a) != (!b)) && y >= y1 && y < y2)
                    {
                        x1 = (y2 - y1) * (x - x2) - (y - y2) * (x2 - x1);
                        if (x1 > 0.0f)
                            styleCount ^= 1;
                    }

                    if (hasStrokes && line > 0)
                    {
                        if (edge.Curve)
                            cs.AddCurve(edge.Cx, edge.Cy, edge.Ax, edge.Ay);
                        else
                            cs.AddVertex(edge.Ax, edge.Ay);
                    }

                    ax = edge.Ax;
                    ay = edge.Ay;
                }
                it.AdvanceBy(edgeIt);
            }
        }
    }

    if (styleCount)
        return true;

    for (UInt i = 0; i < cs.GetNumPaths(); ++i)
    {
        const GCompoundShape::SPath &path = cs.GetPath(i);
        const GFxLineStyle &style = plineStyles[path.GetLineStyle()];

        Float w = (style.GetWidth() < 20.0) ? 20.0f : (Float)style.GetWidth();
        stroker.SetWidth(w);
        stroker.SetLineJoin(GFx_SWFToFxStroke_LineJoin(style.GetJoin()));
        stroker.SetStartLineCap(GFx_SWFToFxStroke_LineCap(style.GetStartCap()));
        stroker.SetEndLineCap(GFx_SWFToFxStroke_LineCap(style.GetEndCap()));
        if (style.GetJoin() == GFxLineStyle::LineJoin_Miter)
            stroker.SetMiterLimit(style.GetMiterSize());

        strokeShape.RemoveAll();
        stroker.GenerateStroke(path, strokeShape);
        if (strokeShape.PointInShape(x, y, true))
            return true;
    }

    return false;
}

// FUNCTION: 0x0094BE20
void GFxPathPacker::AddLineTo(SInt x, SInt y, UInt numBits)
{
    if (EdgesIndex < Edges.size())
        Edges[EdgesIndex] = Edge(x, y);
    else
        Edges.push_back(Edge(x, y));
    EdgesIndex++;
    LinesNum++;
    if (numBits > EdgesNumBits)
        EdgesNumBits = (UByte)numBits;
    else if (numBits == 0)
    {
        UInt ax = x == 0 ? 0 : (UInt(GTL::gabs(x)) << 1);
        UInt ay = y == 0 ? 0 : (UInt(GTL::gabs(y)) << 1);
        EdgesNumBits = GTL::gmax(GBitsUtil::BitCount32(ax | ay), EdgesNumBits);
    }
    Ex += x;
    Ey += y;
}

static __forceinline unsigned SignedMagnitude(int v)
{
    if (v == 0)
        return 0;
    return (v < 0 ? -v : v) * 2;
}

static __forceinline unsigned char MaxByte(unsigned char a, unsigned char b)
{
    return a >= b ? a : b;
}

// Appends a record and updates coordinate totals and bit width.
// From src/ThirdParty_Scaleform/0x0094C030_FUN_0094C030.cpp
// FUNCTION: 0x0094C030
void GFxPathPacker::AddCurve(SInt cx, SInt cy, SInt ax, SInt ay, UInt n)
{
    Edge e(cx, cy, ax, ay);
    if (EdgesIndex < Edges.size())
    {
        Edges[EdgesIndex] = e;
    }
    else
    {
        Edges.push_back(e);
    }
    ++EdgesIndex;
    ++CurvesNum;
    if (n > EdgesNumBits)
        EdgesNumBits = (UByte)n;
    else if (n == 0)
    {
        unsigned aa = SignedMagnitude(cx), bb = SignedMagnitude(cy), cc = SignedMagnitude(ax), dd = SignedMagnitude(ay);
        unsigned v = dd | cc | bb | aa;
        if (v < 0x8000)
        {
            if (v < 0x80)
            {
                if (v < 8)
                {
                    if (v < 2)
                        n = (v < 1 ? 0 : 1);
                    else
                        n = (v < 4 ? 2 : 3);
                }
                else if (v < 0x20)
                    n = (v < 0x10 ? 4 : 5);
                else
                    n = (v < 0x40 ? 6 : 7);
            }
            else if (v < 0x800)
            {
                if (v < 0x200)
                    n = (v < 0x100 ? 8 : 9);
                else
                    n = (v < 0x400 ? 10 : 11);
            }
            else if (v < 0x2000)
                n = (v < 0x1000 ? 12 : 13);
            else
                n = (v < 0x4000 ? 14 : 15);
        }
        else if (v < 0x800000)
        {
            if (v < 0x80000)
            {
                if (v < 0x20000)
                    n = (v < 0x10000 ? 16 : 17);
                else
                    n = (v < 0x40000 ? 18 : 19);
            }
            else if (v < 0x200000)
                n = (v < 0x100000 ? 20 : 21);
            else
                n = (v < 0x400000 ? 22 : 23);
        }
        else if (v < 0x8000000)
        {
            if (v < 0x2000000)
                n = (v < 0x1000000 ? 24 : 25);
            else
                n = (v < 0x4000000 ? 26 : 27);
        }
        else if (v < 0x20000000)
            n = (v < 0x10000000 ? 28 : 29);
        else if (v < 0x40000000)
            n = 30;
        else
            n = (v < 0x80000000u ? 31 : 32);
        n = MaxByte(EdgesNumBits, (unsigned char)n);
        EdgesNumBits = (UByte)n;
    }
    Ex += cx + ax;
    Ey += cy + ay;
}

// FUNCTION: 0x0094CC10
void GFxConstShapeWithStyles::Read(GFxLoadProcess *p, GFxTagType tagType, UInt lenInBytes, bool withStyle)
{
    GFxFillStyleArray fillStyles;
    GFxLineStyleArray lineStyles;
    GFxConstShapeNoStyles::Read(p, tagType, lenInBytes, withStyle, &fillStyles, &lineStyles, NULL);
    UInt i = 0;
    if (fillStyles.size())
    {
        FillStylesNum = (UInt)fillStyles.size();
        pFillStyles = (GFxFillStyle *)GALLOC(FillStylesNum * sizeof(GFxFillStyle));
        if (i < FillStylesNum)
        {
            GFxFillStyle *dst = pFillStyles;
            SPInt delta = (SPInt)&fillStyles[0] - (SPInt)pFillStyles;
            do
            {
                if (dst)
                    ::new (dst) GFxFillStyle(*(GFxFillStyle *)((SPInt)dst + delta));
                ++i;
                ++dst;
            } while (i < FillStylesNum);
        }
    }
    i = 0;
    if (lineStyles.size())
    {
        LineStylesNum = (UInt)lineStyles.size();
        pLineStyles = (GFxLineStyle *)GALLOC(LineStylesNum * sizeof(GFxLineStyle));
        if (i < LineStylesNum)
        {
            GFxLineStyle *dst = pLineStyles;
            SPInt delta = (SPInt)&lineStyles[0] - (SPInt)pLineStyles;
            do
            {
                if (dst)
                    ::new (dst) GFxLineStyle(*(GFxLineStyle *)((SPInt)dst + delta));
                ++i;
                ++dst;
            } while (i < LineStylesNum);
        }
    }
}
