// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxRectangle.h"
#include "gfx/GFxPoint.h"

// FUNCTION: 0x009A6AC0
void GASRectangleProto::ContainsPoint(const GASFnCall& fn)
{
    if (fn.NArgs > 0)
    {
        GASObject* o = fn.Arg(0).ToObject(fn.Env);
        if (o)
        {
            CHECK_THIS_PTR(fn, Rectangle, "Rectangle");
            GASRectangleObject* pthis = (GASRectangleObject*)fn.ThisPtr;
            GASSERT(pthis);
            GASValue params[GFxPoint_NumProperties];
            GASRect r1;
            pthis->GetProperties(fn.Env, r1);
            GFxObject_GetPointProperties(fn.Env, o, params);
            if ((o->GetObjectType() != Object_Point) &&
                (params[GFxPoint_X].IsUndefined() || params[GFxPoint_Y].IsUndefined()))
            {
                return;
            }
            GASPoint pt;
            ((GASPointObject*)o)->GetProperties(fn.Env, pt);
            if (pt.x == r1.Right)
                pt.x += 1.0;
            if (pt.y == r1.Bottom)
                pt.y += 1.0;
            fn.Result->SetBool(r1.Contains(pt));
        }
    }
}
