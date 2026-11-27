// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxNumber.h"

extern const GASValue DAT_00C3FBA0[GFxRectangle_NumProperties];

static void GFxObject_GetRectangleProperties(GASEnvironment* penv, GASObject* pobj, GASValue params[GFxRectangle_NumProperties])
{
    GASStringContext* psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    pobj->GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    pobj->GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    pobj->GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

// FUNCTION: 0x009A7DC0
void GASRectangleProto::Union(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
    GASRectangleObject* pthis = (GASRectangleObject*)fn.ThisPtr;
    GASSERT(pthis);

    GPtr<GASRectangleObject> r = *new GASRectangleObject(fn.Env);
    fn.Result->SetAsObject(r.GetPtr());

    if (fn.NArgs > 0)
    {
        GASRect r3;
        r3.Left = GASNumberUtil::NaN();
        r3.Top = GASNumberUtil::NaN();
        r3.Right = GASNumberUtil::NaN();
        r3.Bottom = GASNumberUtil::NaN();
        GASObject* o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            GSize<GASNumber> sz(params[GFxRectangle_Width].ToNumber(fn.Env),
                                params[GFxRectangle_Height].ToNumber(fn.Env));
            GASNumber x = params[GFxRectangle_X].ToNumber(fn.Env);
            GASNumber y = params[GFxRectangle_Y].ToNumber(fn.Env);
            GASRect r2(x, y, sz.Width + x, sz.Height + y);
            r1.UnionRect(&r3, r2);
            if (GASNumberUtil::IsNaN(params[GFxRectangle_X].ToNumber(fn.Env)))
                r3.Left = GASNumberUtil::NaN();
            if (GASNumberUtil::IsNaN(params[GFxRectangle_Y].ToNumber(fn.Env)))
                r3.Top = GASNumberUtil::NaN();
        }
        r->SetProperties(fn.Env, r3);
    }
    else
    {
        r->SetProperties(fn.Env->GetSC(), DAT_00C3FBA0);
    }
}
