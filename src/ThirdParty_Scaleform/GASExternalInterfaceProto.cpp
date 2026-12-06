// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxExternalInterface.h"
#include "gfx/GFxPlayerImpl.h"
#include "gfx/GFxSoundObject.h"

extern const GASNameFunction g_gasExternalInterfaceFunctionTable[];

// FUNCTION: 0x009CB330 GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction
GASExternalInterfaceCtorFunction::GASExternalInterfaceCtorFunction(GASStringContext *sc)
    // GASExternalInterfaceProto::GlobalCtor (Result = undefined) is folded with this identical body in the exe.
    : GASCFunctionObject(GASSoundProto::GetTransform)
{
    SetConstMemberRaw(sc, "available", GASValue(GASValue::UNSET));

    for (int n = 0; StaticFunctionTable[n].Name; n++)
    {
        SetConstMemberRaw(sc, StaticFunctionTable[n].Name, GASValue(StaticFunctionTable[n].Function),
                          GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                              GASPropFlags::PropFlag_DontEnum);
    }
}

// FUNCTION: 0x009CB400 GASExternalInterfaceCtorFunction::GetMember
bool GASExternalInterfaceCtorFunction::GetMember(GASEnvironment *env, const GASString &name, GASValue *value)
{
    if (env->GetSC()->CompareConstString_CaseCheck(name, "available"))
    {
        GFxMovieRoot *root = env->GetMovieRoot();
        value->SetBool((root->pExtIntfHandler) ? true : false);
        return true;
    }
    return GASFunctionObject::GetMember(env, name, value);
}

// FUNCTION: 0x009CB460 GFxLogBase<GASFnCall>::LogScriptWarning

// FUNCTION: 0x009CB4A0
void GASExternalInterfaceCtorFunction::AddCallback(const GASFnCall &fn)
{
    fn.Result->SetUndefined();
    if (fn.NArgs >= 3)
    {
        GFxMovieRoot *proot = fn.Env->GetMovieRoot();
        const GASString aliasName = fn.Arg(0).ToString(fn.Env, -1);
        const GASFunctionRef func = fn.Arg(2).ToFunction(fn.Env);
        GPtr<GFxCharacterHandle> pthisChar;
        GPtr<GASObject> pthisObj;
        if (fn.Arg(1).GetType() == GASValue::CHARACTER)
        {
            GPtr<GFxASCharacter> pchar(fn.Arg(1).ToASCharacter(fn.Env));
            if (pchar)
                pthisChar = pchar->GetCharacterHandle();
        }
        else
            pthisObj = fn.Arg(1).ToObject(fn.Env);
        proot->AddInvokeAlias(aliasName, pthisChar, pthisObj, func);
        fn.Result->SetBool(true);
    }
}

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

// FUNCTION: 0x009CBB80 GASExternalInterfaceCtorFunction::CreateNewObject
GASObject *GASExternalInterfaceCtorFunction::CreateNewObject(GASEnvironment *env) const
{
    return new GASExternalInterface(env);
}

// FUNCTION: 0x009CB7B0
GASExternalInterface::GASExternalInterface(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_ExternalInterface));
}

// FUNCTION: 0x009CB810 GASPrototype<GASExternalInterface,GASEnvironment>::GASPrototype
template GASPrototype<GASExternalInterface, GASEnvironment>::GASPrototype(GASStringContext *, GASObject *,
                                                                          const GASFunctionRef &);

// FUNCTION: 0x009CB910 GASPrototype<GASExternalInterface>::GetMemberRaw

// FUNCTION: 0x009CBAD0 GASPrototype<GASExternalInterface,GASEnvironment>::~GASPrototype
template GASPrototype<GASExternalInterface, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009CB7A0 GASExternalInterface::GetObjectType

// FUNCTION: 0x009CBBB0
GASExternalInterfaceProto::GASExternalInterfaceProto(GASStringContext *sc, GASObject *prototype,
                                                     const GASFunctionRef &constructor)
    : GASPrototype<GASExternalInterface>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasExternalInterfaceFunctionTable, prototype);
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

const GASNameFunction GASExternalInterfaceCtorFunction::StaticFunctionTable[] = {
    {"addCallback", &GASExternalInterfaceCtorFunction::AddCallback},
    {"call", &GASExternalInterfaceCtorFunction::Call},
    {0, 0}};

const GASNameFunction g_gasExternalInterfaceFunctionTable[] = {{0, 0}};

// FUNCTION: 0x009CB2C0 GASPrototype<GASExternalInterface,GASEnvironment>::SetConstructor
