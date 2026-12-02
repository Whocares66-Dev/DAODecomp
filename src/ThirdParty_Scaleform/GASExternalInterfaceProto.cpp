// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"

template <>
void GASPrototype<GASExternalInterface>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);
extern const GASNameFunction DAT_00B54C48[];

// FUNCTION: 0x009CB7B0 GASExternalInterface::GASExternalInterface
GASExternalInterface::GASExternalInterface(GASEnvironment *env)
{
    Set__proto__(env->GetSC(), env->GetPrototype(GASBuiltin_ExternalInterface));
}

// FUNCTION: 0x009CB910 GASPrototype<GASExternalInterface>::GetMemberRaw

// FUNCTION: 0x009CB810 GASPrototype<GASExternalInterface,GASEnvironment>::GASPrototype
// FUNCTION: 0x009CBBB0
GASExternalInterfaceProto::GASExternalInterfaceProto(GASStringContext *sc, GASObject *prototype,
                                                     const GASFunctionRef &constructor)
    : GASPrototype<GASExternalInterface>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B54C48, prototype);
}

// FUNCTION: 0x009CBAD0 GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype
template GASPrototype<GASExternalInterface, GASEnvironment>::~GASPrototype();

template GASPrototype<GASExternalInterface, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                          const GASFunctionRef &);

// FUNCTION: 0x009CB5F0
void GASExternalInterfaceCtorFunction::Call(const GASFnCall &fn)
{
    GFxMovieRoot *proot = fn.Env->GetMovieRoot();
    if (proot->pExtIntfHandler)
    {
        GASString methodName = fn.Env->GetBuiltin(GASBuiltin_empty_);
        UInt nArgs = 0;
        if (fn.NArgs >= 1)
        {
            methodName = fn.Arg(0).ToString(fn.Env);
            nArgs = fn.NArgs - 1;
        }
        UInt32 argStorage[sizeof(GFxValue) * 10 / sizeof(UInt32)];
        GFxValue *pargArray;
        if (nArgs > 10)
            pargArray = (GFxValue *)GALLOC(sizeof(GFxValue) * nArgs);
        else
            pargArray = (GFxValue *)argStorage;
        proot->pRetValHolder->ResetPos();
        for (UInt i = 0; i < nArgs; ++i)
        {
            const GASValue &val = fn.Arg(i + 1);
            GFxValue *pdestVal = new (pargArray + i) GFxValue;
            proot->ASValue2GFxValue(fn.Env, val, pdestVal);
        }
        proot->ExternalIntfRetVal.SetUndefined();
        proot->pExtIntfHandler->Callback(proot, methodName.IsEmpty() ? NULL : methodName.ToCStr(), pargArray, nArgs);
        *fn.Result = proot->ExternalIntfRetVal;
        if (nArgs > sizeof(argStorage) / sizeof(argStorage[0]))
            GFREE(pargArray);
    }
    else
    {
        const_cast<GASFnCall &>(fn).LogScriptWarning("Warning: ExternalInterface.call - handler is not installed.\n");
        fn.Result->SetUndefined();
    }
}

// FUNCTION: 0x009CBBF0
GASFunctionRef GASExternalInterfaceCtorFunction::Register(GASGlobalContext *pgc)
{
    GASStringContext sc(pgc, 8);
    GASFunctionRef ctor(*new GASExternalInterfaceCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASExternalInterfaceProto(&sc, pgc->GetPrototype(GASBuiltin_Object), ctor);
    pgc->SetPrototype(GASBuiltin_ExternalInterface, proto);
    pgc->FlashExternalPackage->SetMemberRaw(&sc, pgc->GetBuiltin(GASBuiltin_ExternalInterface), GASValue(ctor));
    return ctor;
}

// FUNCTION: 0x009CB460 GFxLogBase<GASFnCall>::LogScriptWarning

// FUNCTION: 0x009CBB80 GASExternalInterfaceCtorFunction::CreateNewObject
GASObject *GASExternalInterfaceCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASExternalInterface(env);
}
