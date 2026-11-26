// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxAction.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxObject.h"
#include "gfx/GFxCharacter.h"

GPtr<GASObject> GASGlobalContext::GetPrototype(GASBuiltinType typeArg) const
{
    GPtr<GASObject> resultVar;
    Prototypes.get(typeArg, &resultVar);
    return resultVar;
}

// FUNCTION: 0x0093A8F0
GASObject* GASEnvironment::OperatorNew(const GASFunctionRef& constructorArg, int nargsArg, int argsTopOffArg)
{
    GASValue newObjValVar;

    if (argsTopOffArg < 0) argsTopOffArg = GetTopIndex();

    if (nargsArg == 1 && constructorArg == GetConstructor(GASBuiltin_Object))
    {
        const GASValue& valVar = Top();
        GASValue objValVar;
        if (valVar.IsNumber() || valVar.IsBoolean() || valVar.IsString())
        {
            objValVar = PrimitiveToTempObject(0);
        }
        else if (valVar.IsObject() || valVar.IsCharacter())
        {
            objValVar = valVar;
        }
        if (!objValVar.IsUndefined())
        {
            GASObject* pobjVar = objValVar.ToObject(this);
            if (pobjVar) pobjVar->AddRef();
            return pobjVar;
        }
    }

    GPtr<GASObject> newObjVar;

    GASValue prototypeValVar;
    if (!constructorArg->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin_prototype), &prototypeValVar))
    {
        GPtr<GASObject> obj = GetGC()->GetPrototype(GASBuiltin_Object);
        prototypeValVar.SetAsObject(obj);
    }

    GASObject* pprotoVar = prototypeValVar.ToObject(this);
    GASFunctionRef ctorVar = constructorArg;
    GASValue ctorValVar;
    if (pprotoVar && pprotoVar->GetMemberRaw(GetSC(), GetBuiltin(GASBuiltin___constructor__), &ctorValVar))
    {
        if (ctorValVar.IsFunction() && !ctorValVar.ToFunction(this).IsNull())
        {
            ctorVar = ctorValVar.ToFunction(this);
        }
    }

    newObjVar = *ctorVar->CreateNewObject(this);
    if (newObjVar)
    {
        newObjVar->Set__proto__(GetSC(), prototypeValVar.ToObject(this));
        newObjVar->Set__constructor__(GetSC(), constructorArg);
    }
    else
    {
        GASString className = GetGC()->FindClassName(this, constructorArg.GetObjectPtr());
        GASString realClassName = GetGC()->FindClassName(this, ctorVar.GetObjectPtr());
        LogScriptError("Error: %s::CreateNewObject returned NULL during creation of %s class instance.\n",
            realClassName.ToCStr(), className.ToCStr());
        return NULL;
    }

    GASValue resultVar;
    GAS_Invoke(constructorArg, &resultVar, newObjVar.GetPtr(), this, nargsArg, argsTopOffArg, 0);
    newObjVar->AddRef();
    return newObjVar.GetPtr();
}
