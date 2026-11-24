// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

#ifndef GFC_NO_FXPLAYER_AS_RECTANGLE

static const GASValue GFxRectangle_DefaultParams[GFxRectangle_NumProperties] =
{
    0,
    0,
    0,
    0
};

static const GASValue GFxRectangle_NaNParams[GFxRectangle_NumProperties] =
{
    GASNumberUtil::NaN(),
    GASNumberUtil::NaN(),
    GASNumberUtil::NaN(),
    GASNumberUtil::NaN()
};

// FUNCTION: 0x009A5F20
static void GFxObject_GetRectangleProperties(GASEnvironment *envArg, GASObject *objArg, GASValue aramsArg[GFxRectangle_NumProperties])
{
    GASStringContext* scVar = envArg->GetSC();
    objArg->GetConstMemberRaw(scVar, "x", &aramsArg[GFxRectangle_X]);
    objArg->GetConstMemberRaw(scVar, "y", &aramsArg[GFxRectangle_Y]);
    objArg->GetConstMemberRaw(scVar, "width", &aramsArg[GFxRectangle_Width]);
    objArg->GetConstMemberRaw(scVar, "height", &aramsArg[GFxRectangle_Height]);
}

const GASNameFunction GASRectangleProto::FunctionTable[] =
{
    { "clone", &GASRectangleProto::Clone },
    { "contains", &GASRectangleProto::Contains },
    { "containsPoint", &GASRectangleProto::ContainsPoint },
    { "containsRectangle", &GASRectangleProto::ContainsRectangle },
    { "equals", &GASRectangleProto::Equals },
    { "inflate", &GASRectangleProto::Inflate },
    { "inflatePoint", &GASRectangleProto::InflatePoint },
    { "intersection", &GASRectangleProto::Intersection },
    { "intersects", &GASRectangleProto::Intersects },
    { "isEmpty", &GASRectangleProto::IsEmpty },
    { "offset", &GASRectangleProto::Offset },
    { "offsetPoint", &GASRectangleProto::OffsetPoint },
    { "setEmpty", &GASRectangleProto::SetEmpty },
    { "toString", &GASRectangleProto::ToString },
    { "union", &GASRectangleProto::Union },
    { 0, 0 }
};

void GASRectangleProto::ContainsRectangle(const GASFnCall& fnArg)
{
    if (fnArg.NArgs > 0)
    {
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if ( NULL != pVar )
        {
            CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
            GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
            GASSERT(thisVar);
            GASRect r1Var;
            GASValue r2vVar[GFxRectangle_NumProperties];

            thisVar->GetProperties(fnArg.Env, r1Var);

            GFxObject_GetRectangleProperties(fnArg.Env, pVar, r2vVar);

            if ( r2vVar[GFxRectangle_X].IsUndefined() || r2vVar[GFxRectangle_Y].IsUndefined() ||
            r2vVar[GFxRectangle_Width].IsUndefined() || r2vVar[GFxRectangle_Height].IsUndefined() )
            {
                return;
            }

            GASRect r2Var(r2vVar[GFxRectangle_X].ToNumber(fnArg.Env),
            r2vVar[GFxRectangle_Y].ToNumber(fnArg.Env),
            GSize<GASNumber>(r2vVar[GFxRectangle_Width].ToNumber(fnArg.Env),
            r2vVar[GFxRectangle_Height].ToNumber(fnArg.Env)));
            fnArg.Result->SetBool(r1Var.Contains(r2Var));

        }
    }
}

#else
#endif
