// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxFunction.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxCharacter.h"

__forceinline GASFnCall::~GASFnCall()
{
}

// FUNCTION: 0x00981530
void GASFunctionProto::Apply(const GASFnCall &fn)
{
    GPtr<GASObject> objHolder;
    GPtr<GFxASCharacter> charHolder;
    GASObjectInterface *pthis = 0;
    int nargs = 0;

    fn.Result->SetUndefined();

    GPtr<GASArrayObject> pargs;
    if (fn.NArgs >= 1)
    {
        pthis = fn.Arg(0).ToObjectInterface(fn.Env);
        if (pthis)
        {
            if (pthis->IsASCharacter())
                charHolder = pthis->ToASCharacter();
            else
                objHolder = static_cast<GASObject *>(pthis);
        }
    }
    if (fn.NArgs >= 2)
    {
        GASObject *pobj = fn.Arg(1).ToObject(fn.Env);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            pargs = (GASArrayObject *)pobj;
            nargs = pargs->GetSize();
            if (nargs > 0)
            {
                for (int i = nargs - 1; i >= 0; --i)
                {
                    fn.Env->Push(*pargs->GetElementPtr(i));
                }
            }
        }
    }

    GASValue result;
    if (!fn.ThisFunctionRef.IsNull())
    {
        fn.ThisFunctionRef.Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()));
    }
    else
    {
        GPtr<GASFunctionObject> func = static_cast<GASFunctionObject *>(fn.ThisPtr);
        func->Invoke(GASFnCall(&result, pthis, fn.Env, nargs, fn.Env->GetTopIndex()), 0);
    }
    if (nargs > 0)
        fn.Env->Drop(nargs);

    *fn.Result = result;
}
