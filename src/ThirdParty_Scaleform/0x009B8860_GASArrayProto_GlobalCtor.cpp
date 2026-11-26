// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"

// FUNCTION: 0x009B8860
void GASArrayProto::GlobalCtor(const GASFnCall& fn)
{
    GPtr<GASArrayObject> obj = *new GASArrayObject(fn.Env);
    obj->SetMember(fn.Env, fn.Env->GetBuiltin(GASBuiltin_length), GASValue(0), GASPropFlags::PropFlag_DontEnum);
    GASFunctionRef ctor = fn.Env->GetConstructor(GASBuiltin_Array);
    obj->Set_constructor(fn.Env->GetSC(), ctor);
    if (fn.NArgs != 0)
        obj->InitArray(fn);
    fn.Result->SetAsObject(obj.GetPtr());
}
