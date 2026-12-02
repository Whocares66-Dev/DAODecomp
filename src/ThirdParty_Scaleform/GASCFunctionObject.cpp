// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxObject.h"
#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"

// From src/ThirdParty_Scaleform/0x009206B0_FUN_009206B0.cpp
// FUNCTION: 0x009206B0
bool GASCFunctionObject::IsNull() const
{
    return pFunction == 0;
}

// From src/ThirdParty_Scaleform/0x00980B60_FUN_00980B60.cpp
// FUNCTION: 0x00980B60
GASEnvironment *GASCFunctionObject::GetEnvironment(const GASFnCall &fn, GPtr<GFxASCharacter> *ptargetCh)
{
    return fn.Env;
}

// From src/ThirdParty_Scaleform/0x00980B70_FUN_00980B70.cpp
// FUNCTION: 0x00980B70
bool GASCFunctionObject::operator==(const GASFunctionObject &f) const
{
    return f.IsCFunction() && pFunction == static_cast<const GASCFunctionObject &>(f).pFunction;
}

__forceinline GASFnCall::~GASFnCall()
{
}

// From src/ThirdParty_Scaleform/0x00981090_FUN_00981090.cpp
// FUNCTION: 0x00981090
void GASCFunctionObject::Invoke(const GASFnCall &fn, GASLocalFrame *localFrame, const char *pmethodName) throw()
{
    if (pFunction)
    {
        GASObjectInterface *pthis = fn.ThisPtr;
        if (pthis && pthis->IsSuper())
        {
            GASSuperObject &super = static_cast<GASSuperObject &>(*pthis);
            GASFnCall fnCall(fn.Result, super.GetRealThis(), fn.Env, fn.NArgs, fn.FirstArgBottomIndex);
            pFunction(fnCall);
            super.ResetAltProto();
        }
        else
            pFunction(fn);
    }
}

// FUNCTION: 0x00981860
GASCFunctionObject::GASCFunctionObject(GASStringContext *psc) : GASFunctionObject(0), pFunction(0)
{
}

GASCFunctionObject::GASCFunctionObject(GASEnvironment *penv) : GASFunctionObject(0), pFunction(0)
{
}

// FUNCTION: 0x00981890
GASCFunctionObject::GASCFunctionObject(GASStringContext *psc, GASObject *pprototype, GASCFunctionPtr func) throw()
    : GASFunctionObject(0), pFunction(func)
{
    GASObject::Set__proto__(psc, 0);
}

// FUNCTION: 0x00981920
GASCFunctionObject::GASCFunctionObject(GASCFunctionPtr func) : GASFunctionObject(0), pFunction(func)
{
}

// At 0x00981950 (bytes identical; not annotated: the address library names its callee 0x00981810
// GASObject::~GASObject, which is GASFunctionObject::~GASFunctionObject, see dev/proposed-names.tsv).
GASCFunctionObject::~GASCFunctionObject()
{
}
