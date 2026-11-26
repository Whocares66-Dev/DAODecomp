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

// FUNCTION: 0x009A6C40
void GASRectangleProto::ContainsRectangle(const GASFnCall& fn)
{
    if (fn.NArgs > 0)
    {
        GASObject* o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
            GASRectangleObject* pthis = (GASRectangleObject*)fn.ThisPtr;
            GASSERT(pthis);
            GASRect r1;
            GASValue params[GFxRectangle_NumProperties];
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetRectangleProperties(fn.Env, o, params);
            if (!params[GFxRectangle_X].IsUndefined() &&
                !params[GFxRectangle_Y].IsUndefined() &&
                !params[GFxRectangle_Width].IsUndefined() &&
                !params[GFxRectangle_Height].IsUndefined())
            {
                GASRect r2(params[GFxRectangle_X].ToNumber(fn.Env),
                           params[GFxRectangle_Y].ToNumber(fn.Env),
                           GSize<GASNumber>(params[GFxRectangle_Width].ToNumber(fn.Env),
                                            params[GFxRectangle_Height].ToNumber(fn.Env)));
                fn.Result->SetBool(r1.Contains(r2));
                return;
            }
        }
    }
}
