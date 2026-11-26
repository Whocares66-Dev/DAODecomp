// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxValue.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

static void GFxObject_GetRectangleProperties(GASEnvironment* penv, GASObject* pobj, GASValue params[GFxRectangle_NumProperties])
{
    GASStringContext* psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    pobj->GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    pobj->GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    pobj->GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

// FUNCTION: 0x009A7B50
void GASRectangleProto::Intersection(const GASFnCall& fn)
{
    GASRect r3(0, 0, 0, 0);
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject* pthis = (GASRectangleObject*)fn.ThisPtr;
    GASSERT(pthis);
    if (fn.NArgs > 0)
    {
        GASObject* o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            GASRect r2(params[GFxRectangle_X].ToNumber(fn.Env),
                       params[GFxRectangle_Y].ToNumber(fn.Env),
                       GSize<GASNumber>(params[GFxRectangle_Width].ToNumber(fn.Env),
                                        params[GFxRectangle_Height].ToNumber(fn.Env)));
            r1.IntersectRect(&r3, r2);
            if (r3.Width() == 0 || r3.Height() == 0)
                r3.SetRect(0, 0, 0, 0);
        }
    }
    GPtr<GASRectangleObject> r = *new GASRectangleObject(fn.Env);
    r->SetProperties(fn.Env, r3);
    fn.Result->SetAsObject(r.GetPtr());
}
