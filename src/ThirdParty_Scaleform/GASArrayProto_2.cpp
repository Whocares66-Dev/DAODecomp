// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxArray.h"
#include "gfx/GFxNumber.h"
#include "gfx/GFxLog.h"
#include "gfx/GContainers.h"

// From src/ThirdParty_Scaleform/0x009B6080_GASArrayProto_join.cpp
// FUNCTION: 0x009B6080
void GASArrayProto::join(const GASFnCall& fn)
{
    CHECK_THIS_PTR(fn, Array, "Array");
    GASArrayObject* pThis = (GASArrayObject*) fn.ThisPtr;
    GASSERT(pThis);

    const char* retVal;
    if (fn.NArgs == 0)
        retVal = pThis->JoinToString(fn.Env, ",");
    else
    {
        GASString sa(fn.Arg(0).ToString(fn.Env));
        retVal = pThis->JoinToString(fn.Env, sa.ToCStr());
    }
    fn.Result->SetString(fn.Env->CreateString(retVal));
}

// From src/ThirdParty_Scaleform/0x009B8860_GASArrayProto_GlobalCtor.cpp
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
