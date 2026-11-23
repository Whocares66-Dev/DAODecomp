// FLAGS: /O2 /Ob1 /Oy /GS /EHsc /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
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

static GASValue GFxRectangle_ComputeTopLeft(GASEnvironment *envArg, GASRect rArg)
{
    GPtr<GASPointObject> gptVar = *new GASPointObject(envArg);
    GASPointObject* ptVar = gptVar.GetPtr();
    ptVar->SetProperties(envArg, rArg.TopLeft());
    return ptVar;
}

static GASValue GFxRectangle_ComputeBottomRight(GASEnvironment *envArg, GASRect rArg)
{
    GPtr<GASPointObject> gptVar = *new GASPointObject(envArg);
    GASPointObject* ptVar = gptVar.GetPtr();
    ptVar->SetProperties(envArg, rArg.BottomRight());
    return ptVar;
}

static GASValue GFxRectangle_ComputeSize(GASEnvironment *envArg, GASRect rArg)
{
    GPtr<GASPointObject> gptVar = *new GASPointObject(envArg);
    GASPointObject *ptVar = gptVar.GetPtr();
    ptVar->SetProperties(envArg, GASPoint(rArg.Width(), rArg.Height()));
    return ptVar;
}

static void GFxRectangle_SetTopLeft(GASEnvironment *envArg, const GASValue &valArg, GASRect &rArg)
{
    if (valArg.ToObject() != NULL)
    {
        GASObject* oVar = valArg.ToObject();
        GASPoint ptVar;
        GFxObject_GetPointProperties(envArg, oVar, ptVar);
        rArg.SetTopLeft(ptVar);
    }
}

static void GFxRectangle_SetBottomRight(GASEnvironment *envArg, const GASValue &valArg, GASRect &rArg)
{
    if (valArg.ToObject() != NULL)
    {
        GASObject* oVar = valArg.ToObject();
        GASPoint ptVar;
        GFxObject_GetPointProperties(envArg, oVar, ptVar);
        rArg.SetBottomRight(ptVar);
    }
}

static void GFxRectangle_SetSize(GASEnvironment *envArg, const GASValue &valArg, GASRect &rArg)
{
    if (valArg.ToObject() != NULL)
    {
        GASObject* oVar = valArg.ToObject();
        GASPoint ptVar;
        GFxObject_GetPointProperties(envArg, oVar, ptVar);
        rArg.SetSize(ptVar.x, ptVar.y);
    }
}

GASRectangleObject::GASRectangleObject(GASEnvironment *envArg)
{
    Set__proto__(envArg->GetSC(), envArg->GetPrototype(GASBuiltin_Rectangle));
    SetProperties(envArg->GetSC(), GFxRectangle_DefaultParams);
}

bool GASRectangleObject::GetMember(GASEnvironment *envArg, const GASString &nameArg, GASValue* valArg)
{

    if (nameArg == "left")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = rVar.Left;
        return true;
    }
    else if (nameArg == "right")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = rVar.Right;
        return true;
    }
    else if (nameArg == "top")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = rVar.Top;
        return true;
    }
    else if (nameArg == "bottom")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = rVar.Bottom;
        return true;
    }
    else if (nameArg == "topLeft")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = GFxRectangle_ComputeTopLeft(envArg, rVar);
        return true;
    }
    else if (nameArg == "bottomRight")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = GFxRectangle_ComputeBottomRight(envArg, rVar);
        return true;
    }
    else if (nameArg == "size")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        *valArg = GFxRectangle_ComputeSize(envArg, rVar);
        return true;
    }

    return GASObject::GetMember(envArg, nameArg, valArg);
}

bool GASRectangleObject::SetMember(GASEnvironment *envArg, const GASString &nameArg, const GASValue &valArg, const GASPropFlags& flagsArg)
{
    if (flagsArg.GetFlags() & GASPropFlags::PropFlag_ReadOnly)
    {
        return false;
    }

    if (nameArg == "left")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        rVar.Left = valArg.ToNumber(envArg);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "top")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        rVar.Top = valArg.ToNumber(envArg);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "right")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        rVar.Right = valArg.ToNumber(envArg);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "bottom")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        rVar.Bottom = valArg.ToNumber(envArg);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "topLeft")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        GFxRectangle_SetTopLeft(envArg, valArg, rVar);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "bottomRight")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        GFxRectangle_SetBottomRight(envArg, valArg, rVar);
        SetProperties(envArg, rVar);
        return true;
    }
    else if (nameArg == "size")
    {
        GASRect rVar;
        GetProperties(envArg, rVar);
        GFxRectangle_SetSize(envArg, valArg, rVar);
        SetProperties(envArg, rVar);
        return true;
    }
    return GASObject::SetMember(envArg, nameArg, valArg, flagsArg);
}

void GASRectangleObject::GetProperties(GASStringContext *scArg, GASValue aramsArg[GFxRectangle_NumProperties])
{
    GetConstMemberRaw(scArg, "x", &(aramsArg[GFxRectangle_X]));
    GetConstMemberRaw(scArg, "y", &(aramsArg[GFxRectangle_Y]));
    GetConstMemberRaw(scArg, "width", &(aramsArg[GFxRectangle_Width]));
    GetConstMemberRaw(scArg, "height", &(aramsArg[GFxRectangle_Height]));
}

void GASRectangleObject::GetProperties(GASEnvironment *envArg, GASRect &rArg)
{
    GASStringContext *scVar = envArg->GetSC();
    GASValue aramsVar[GFxRectangle_NumProperties];
    GetConstMemberRaw(scVar, "x", &(aramsVar[GFxRectangle_X]));
    GetConstMemberRaw(scVar, "y", &(aramsVar[GFxRectangle_Y]));
    GetConstMemberRaw(scVar, "width", &(aramsVar[GFxRectangle_Width]));
    GetConstMemberRaw(scVar, "height", &(aramsVar[GFxRectangle_Height]));
    rArg.SetRect(aramsVar[GFxRectangle_X].ToNumber(envArg),
    aramsVar[GFxRectangle_Y].ToNumber(envArg),
    GSize<GASNumber>(aramsVar[GFxRectangle_Width].ToNumber(envArg),
    aramsVar[GFxRectangle_Height].ToNumber(envArg)));
}

void GASRectangleObject::SetProperties(GASStringContext *scArg, const GASValue aramsArg[GFxRectangle_NumProperties])
{
    SetConstMemberRaw(scArg, "x", aramsArg[GFxRectangle_X]);
    SetConstMemberRaw(scArg, "y", aramsArg[GFxRectangle_Y]);
    SetConstMemberRaw(scArg, "width", aramsArg[GFxRectangle_Width]);
    SetConstMemberRaw(scArg, "height", aramsArg[GFxRectangle_Height]);
}

void GASRectangleObject::SetProperties(GASEnvironment *envArg, const GASRect &rArg)
{
    GASStringContext *scVar = envArg->GetSC();
    SetConstMemberRaw(scVar, "x", rArg.Left);
    SetConstMemberRaw(scVar, "y", rArg.Top);
    SetConstMemberRaw(scVar, "width", rArg.Width());
    SetConstMemberRaw(scVar, "height", rArg.Height());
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

GASRectangleProto::GASRectangleProto(GASStringContext *scArg, GASObject* prototypeArg, const GASFunctionRef& constructorArg) :
GASPrototype<GASRectangleObject>(scArg, prototypeArg, constructorArg)
{

    for(int iVar = 0; FunctionTable[iVar].Name; iVar++)
    {
        GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString(FunctionTable[iVar].Name),
        GASFunctionRef (*new GASFunctionObject(scArg, prototypeArg, FunctionTable[iVar].Function)),
        GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete);
    }

    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("left"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("top"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("right"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("bottom"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("topLeft"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("bottomRight"), 0, GASPropFlags::PropFlag_DontDelete);
    GASRectangleObject::SetMemberRaw(scArg, scArg->CreateConstString("size"), 0, GASPropFlags::PropFlag_DontDelete);

}

void GASRectangleProto::GlobalCtor(const GASFnCall& fnArg)
{
    GPtr<GASRectangleObject> rectVar = *new GASRectangleObject(fnArg.Env);
    fnArg.Result->SetAsObject(rectVar.GetPtr());

    if (fnArg.NArgs > 0)
    {
        GASValue aramsVar[GFxRectangle_NumProperties];
        aramsVar[GFxRectangle_X] = fnArg.Arg(0);
        if (fnArg.NArgs > 1)
        {
            aramsVar[GFxRectangle_Y] = fnArg.Arg(1);
            if (fnArg.NArgs > 2)
            {
                aramsVar[GFxRectangle_Width] = fnArg.Arg(2);
                if (fnArg.NArgs > 3)
                {
                    aramsVar[GFxRectangle_Height] = fnArg.Arg(3);
                }
            }
        }

        rectVar->SetProperties(fnArg.Env->GetSC(), aramsVar);
    }
}

void GASRectangleProto::Clone(const GASFnCall &fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject* p_thisVar = (GASRectangleObject*) fnArg.ThisPtr;
    GASSERT(p_thisVar);
    GPtr<GASRectangleObject> p_cloneVar = *new GASRectangleObject(fnArg.Env);
    GASValue aramsVar[GFxRectangle_NumProperties];
    p_thisVar->GetProperties(fnArg.Env->GetSC(), aramsVar);

    p_cloneVar.GetPtr()->SetProperties(fnArg.Env->GetSC(), aramsVar);

    fnArg.Result->SetAsObject(p_cloneVar.GetPtr());
}

void GASRectangleProto::Contains(const GASFnCall& fnArg)
{
    if (fnArg.NArgs > 1)
    {
        GASValue pxVar = fnArg.Arg(0);
        GASValue pyVar = fnArg.Arg(1);
        CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
        GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
        GASSERT(thisVar);
        GASRect rVar;

        thisVar->GetProperties(fnArg.Env, rVar);

        GASNumber xnVar = pxVar.ToNumber(fnArg.Env);
        GASNumber ynVar = pyVar.ToNumber(fnArg.Env);

        if (xnVar == rVar.Right)
        {
            xnVar += 1.0;
        }
        if (ynVar == rVar.Bottom)
        {
            ynVar += 1.0;
        }
        fnArg.Result->SetBool(rVar.Contains(xnVar, ynVar));

    }
    else
    {
        fnArg.Result->SetBool(false);
    }
}

void GASRectangleProto::ContainsPoint(const GASFnCall& fnArg)
{
    if (fnArg.NArgs > 0)
    {
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if ( NULL != pVar )
        {
            CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
            GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
            GASSERT(thisVar);
            GASRect rVar;
            GASValue tvVar[GFxPoint_NumProperties];

            thisVar->GetProperties(fnArg.Env, rVar);

            GFxObject_GetPointProperties(fnArg.Env, pVar, tvVar);

            if ( (pVar->GetObjectType() != Object_Point) && (tvVar[GFxPoint_X].IsUndefined() || tvVar[GFxPoint_Y].IsUndefined()) )
            {
                return;
            }

            GASPoint ptVar;
            ((GASPointObject*)pVar)->GetProperties(fnArg.Env, ptVar);

            if (ptVar.x == rVar.Right)
            {
                ptVar.x += 1.0;
            }
            if (ptVar.y == rVar.Bottom)
            {
                ptVar.y += 1.0;
            }
            fnArg.Result->SetBool(rVar.Contains(ptVar));

        }
    }
}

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

void GASRectangleProto::Equals(const GASFnCall& fnArg)
{
    bool retVar = false;
    if ( fnArg.NArgs > 0 )
    {
        GASObject *pVar = fnArg.Arg(0).ToObject();
        if (( NULL != pVar) && (pVar->GetObjectType() == Object_Rectangle))
        {
            CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
            GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
            GASSERT(thisVar);
            GPtr<GASRectangleObject> arrVar = (GASRectangleObject*)pVar;
            GASRect r1Var, r2Var;

            thisVar->GetProperties(fnArg.Env, r1Var);

            arrVar->GetProperties(fnArg.Env, r2Var);
            retVar = (r1Var == r2Var);
        }
    }
    fnArg.Result->SetBool(retVar);
}

void GASRectangleProto::Inflate(const GASFnCall& fnArg)
{
    GASValue dwVar, dhVar;
    if (fnArg.NArgs > 0)
    {
        dwVar = fnArg.Arg(0);
        if (fnArg.NArgs > 1)
        {
            dhVar = fnArg.Arg(1);
        }
    }
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    GASRect o1Var;

    thisVar->GetProperties(fnArg.Env, o1Var);

    o1Var.Expand(dwVar.ToNumber(fnArg.Env), dhVar.ToNumber(fnArg.Env));
    thisVar->SetProperties(fnArg.Env, o1Var);

}

void GASRectangleProto::InflatePoint(const GASFnCall& fnArg)
{
    if (fnArg.NArgs > 0)
    {
        CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
        GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
        GASSERT(thisVar);
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if ( NULL == pVar )
        {
            thisVar->SetProperties(fnArg.Env->GetSC(), GFxRectangle_NaNParams);
            return;
        }
        GASRect o1Var;
        GASPoint o2Var;

        thisVar->GetProperties(fnArg.Env, o1Var);

        GFxObject_GetPointProperties(fnArg.Env, pVar, o2Var);

        o1Var.Expand(o2Var.x, o2Var.y);

        thisVar->SetProperties(fnArg.Env, o1Var);
    }
}

void GASRectangleProto::Intersection(const GASFnCall& fnArg)
{
    GASRect retVar(0,0,0,0);
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    if (fnArg.NArgs > 0)
    {
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if (pVar != NULL)
        {
            GASRect o1Var;
            GASValue o2vVar[GFxRectangle_NumProperties];

            thisVar->GetProperties(fnArg.Env, o1Var);

            GFxObject_GetRectangleProperties(fnArg.Env, pVar, o2vVar);
            GASRect o2Var(o2vVar[GFxRectangle_X].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Y].ToNumber(fnArg.Env),
            GSize<GASNumber>(o2vVar[GFxRectangle_Width].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Height].ToNumber(fnArg.Env)));

            o1Var.IntersectRect(&retVar, o2Var);

            if ( (retVar.Width() == 0) || (retVar.Height() == 0) )
            {
                retVar.SetRect(0, 0, 0, 0);
            }

        }
    }
    GPtr<GASRectangleObject> objVar = *new GASRectangleObject(fnArg.Env);
    objVar.GetPtr()->SetProperties(fnArg.Env, retVar);
    fnArg.Result->SetAsObject(objVar.GetPtr());
}

void GASRectangleProto::Intersects(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    bool retVar = false;
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    if (fnArg.NArgs > 0)
    {
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if (pVar != NULL)
        {
            GASRect o1Var;
            GASValue o2vVar[GFxRectangle_NumProperties];

            thisVar->GetProperties(fnArg.Env, o1Var);

            GFxObject_GetRectangleProperties(fnArg.Env, pVar, o2vVar);
            GASRect o2Var(o2vVar[GFxRectangle_X].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Y].ToNumber(fnArg.Env),
            GSize<GASNumber>(o2vVar[GFxRectangle_Width].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Height].ToNumber(fnArg.Env)));

            GASRect rVar(0,0,0,0);
            o1Var.IntersectRect(&rVar, o2Var);
            retVar = true;

            if ( (rVar.Width() == 0) || (rVar.Height() == 0) )
            {
                retVar = false;
            }

        }
    }
    fnArg.Result->SetBool(retVar);
}

void GASRectangleProto::IsEmpty(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    bool retVar = false;
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    GASValue aramsVar[GFxRectangle_NumProperties];
    thisVar->GetProperties(fnArg.Env->GetSC(), aramsVar);

    if ( GASNumberUtil::IsNaN(aramsVar[GFxRectangle_Width].ToNumber(fnArg.Env)) ||
    GASNumberUtil::IsNaN(aramsVar[GFxRectangle_Height].ToNumber(fnArg.Env)) )
    {
        retVar = true;
    }
    else
    {
        GASRect o1Var = (aramsVar[GFxRectangle_X].ToNumber(fnArg.Env),
        aramsVar[GFxRectangle_Y].ToNumber(fnArg.Env),
        GSize<GASNumber>(aramsVar[GFxRectangle_Width].ToNumber(fnArg.Env),
        aramsVar[GFxRectangle_Height].ToNumber(fnArg.Env)));
        retVar = o1Var.IsEmpty();
    }

    fnArg.Result->SetBool(retVar);
}

void GASRectangleProto::Offset(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASValue dxVar, dyVar;
    if (fnArg.NArgs > 0)
    {
        dxVar = fnArg.Arg(0);
        if (fnArg.NArgs > 1)
        {
            dyVar = fnArg.Arg(1);
        }
    }
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    GASValue o1Var[GFxRectangle_NumProperties];

    thisVar->GetProperties(fnArg.Env->GetSC(), o1Var);

    o1Var[GFxRectangle_X] = o1Var[GFxRectangle_X].ToNumber(fnArg.Env) + dxVar.ToNumber(fnArg.Env);
    o1Var[GFxRectangle_Y] = o1Var[GFxRectangle_Y].ToNumber(fnArg.Env) + dyVar.ToNumber(fnArg.Env);
    thisVar->SetProperties(fnArg.Env->GetSC(), o1Var);

}

void GASRectangleProto::OffsetPoint(const GASFnCall& fnArg)
{
    if (fnArg.NArgs > 0)
    {
        CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
        GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
        GASSERT(thisVar);
        GASObject* pVar = fnArg.Arg(0).ToObject();
        GASValue o1vVar[GFxRectangle_NumProperties];
        if ( NULL == pVar )
        {

            thisVar->GetProperties(fnArg.Env->GetSC(), o1vVar);
            o1vVar[GFxRectangle_X] = GASNumberUtil::NaN();
            o1vVar[GFxRectangle_Y] = GASNumberUtil::NaN();
            thisVar->SetProperties(fnArg.Env->GetSC(), o1vVar);
            return;
        }

        GASValue o2vVar[GFxPoint_NumProperties];
        GFxObject_GetPointProperties(fnArg.Env, pVar, o2vVar);

        if ( (pVar->GetObjectType() != Object_Point) && (o2vVar[GFxPoint_X].IsUndefined() || o2vVar[GFxPoint_Y].IsUndefined()) )
        {

            thisVar->GetProperties(fnArg.Env->GetSC(), o1vVar);
            o1vVar[GFxRectangle_X] = GASNumberUtil::NaN();
            o1vVar[GFxRectangle_Y] = GASNumberUtil::NaN();
            thisVar->SetProperties(fnArg.Env->GetSC(), o1vVar);
            return;
        }

        thisVar->GetProperties(fnArg.Env->GetSC(), o1vVar);

        o1vVar[GFxRectangle_X] = o1vVar[GFxRectangle_X].ToNumber(fnArg.Env) + o2vVar[GFxPoint_X].ToNumber(fnArg.Env);
        o1vVar[GFxRectangle_Y] = o1vVar[GFxRectangle_Y].ToNumber(fnArg.Env) + o2vVar[GFxPoint_Y].ToNumber(fnArg.Env);

        thisVar->SetProperties(fnArg.Env->GetSC(), o1vVar);
    }
}

void GASRectangleProto::SetEmpty(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    thisVar->SetProperties(fnArg.Env, GASRect(0, 0, 0, 0));
}

void GASRectangleProto::ToString(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject* thisVar = (GASRectangleObject*) fnArg.ThisPtr;
    GASSERT(thisVar);
    if (!thisVar) return;

    GASValue aramsVar[GFxRectangle_NumProperties];
    thisVar->GetProperties(fnArg.Env->GetSC(), aramsVar);

    GASString psVar[4] =
    {
        aramsVar[GFxRectangle_X].ToString(fnArg.Env, 6),
        aramsVar[GFxRectangle_Y].ToString(fnArg.Env, 6),
        aramsVar[GFxRectangle_Width].ToString(fnArg.Env, 6),
        aramsVar[GFxRectangle_Height].ToString(fnArg.Env, 6)
    };

    GFxString strVar;
    strVar += "(x=";
    strVar += psVar[0].ToCStr();
    strVar += ", y=";
    strVar += psVar[1].ToCStr();
    strVar += ", width=";
    strVar += psVar[2].ToCStr();
    strVar += ", height=";
    strVar += psVar[3].ToCStr();
    strVar += ")";

    fnArg.Result->SetString(fnArg.Env->CreateString(strVar));
}

void GASRectangleProto::Union(const GASFnCall& fnArg)
{
    CHECK_THIS_PTR(fnArg, Rectangle, "Rectangle");
    GASRectangleObject *thisVar = (GASRectangleObject*)fnArg.ThisPtr;
    GASSERT(thisVar);
    GPtr<GASRectangleObject> objVar = *new GASRectangleObject(fnArg.Env);
    fnArg.Result->SetAsObject(objVar.GetPtr());
    if (fnArg.NArgs > 0)
    {
        GASRect retVar(GASNumberUtil::NaN(), GASNumberUtil::NaN(), GASNumberUtil::NaN(), GASNumberUtil::NaN());
        GASObject* pVar = fnArg.Arg(0).ToObject();
        if (pVar != NULL)
        {
            GASRect o1Var;
            GASValue o2vVar[GFxRectangle_NumProperties];

            thisVar->GetProperties(fnArg.Env, o1Var);

            GFxObject_GetRectangleProperties(fnArg.Env, pVar, o2vVar);
            GASRect o2Var(o2vVar[GFxRectangle_X].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Y].ToNumber(fnArg.Env),
            GSize<GASNumber>(o2vVar[GFxRectangle_Width].ToNumber(fnArg.Env),
            o2vVar[GFxRectangle_Height].ToNumber(fnArg.Env)));

            o1Var.UnionRect(&retVar, o2Var);
            if (GASNumberUtil::IsNaN(o2vVar[GFxRectangle_X].ToNumber(fnArg.Env)))
            {
                retVar.Left = GASNumberUtil::NaN();
            }
            if (GASNumberUtil::IsNaN(o2vVar[GFxRectangle_Y].ToNumber(fnArg.Env)))
            {
                retVar.Top = GASNumberUtil::NaN();
            }

        }
        objVar.GetPtr()->SetProperties(fnArg.Env, retVar);
    }
    else
    {
        objVar.GetPtr()->SetProperties(fnArg.Env->GetSC(), GFxRectangle_NaNParams);
    }
}

#else

void GASRectangle_DummyFunction() {}

#endif
