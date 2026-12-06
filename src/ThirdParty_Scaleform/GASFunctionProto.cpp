// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxArray.h"

extern const GASNameFunction g_gasFunctionProtoFunctionTable[] = {
    {"apply", &GASFunctionProto::Apply}, {"call", &GASFunctionProto::Call}, {0, 0}};

template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype);

// From src/ThirdParty_Scaleform/0x00980FA0_FUN_00980FA0.cpp
// FUNCTION: 0x00980FA0 GASEnvironment::CallTop
GASValue (GASEnvironment::*EmitEnvCallTop())(int) const
{
    return &GASEnvironment::CallTop;
}

// FUNCTION: 0x00981220
void GASFunctionProto::Call(const GASFnCall &fn)
{
    GPtr<GASObject> objectHolder;
    GPtr<GFxASCharacter> charHolder;
    GASObjectInterface *pthis = NULL;
    int nArgs = 0;
    fn.Result->SetUndefined();
    if (fn.NArgs >= 1)
    {
        pthis = fn.Arg(0).ToObjectInterface(fn.Env);
        if (pthis)
        {
            if (pthis->IsASCharacter())
                charHolder = pthis->ToASCharacter();
            else
                objectHolder = static_cast<GASObject *>(pthis);
        }
    }
    if (fn.NArgs >= 2)
        nArgs = fn.NArgs - 1;
    GASValue result;
    if (!fn.ThisFunctionRef.IsNull())
    {
        fn.ThisFunctionRef.Invoke(GASFnCall(&result, pthis, fn.Env, nArgs, fn.Env->GetTopIndex() - 4));
    }
    else
    {
        GPtr<GASFunctionObject> func = static_cast<GASFunctionObject *>(fn.ThisPtr);
        func->Invoke(GASFnCall(&result, pthis, fn.Env, nArgs, fn.Env->GetTopIndex() - 4), NULL);
    }
    *fn.Result = result;
}

// FUNCTION: 0x00981420 GASPagedStack<GPtr<GASFunctionObject> >::PushPage

// From src/ThirdParty_Scaleform/0x00981490_FUN_00981490.cpp
// FUNCTION: 0x00981490
void GASEnvironment::AddFrameBarrier()
{
    LocalFrames.push_back(0);
}

// From src/ThirdParty_Scaleform/0x009814D0_FUN_009814D0.cpp
// FUNCTION: 0x009814D0
void GASEnvironment::CallPush(const GASFunctionObject *funcObjArg)
{
    CallStack.Push(GPtr<GASFunctionObject>(const_cast<GASFunctionObject *>(funcObjArg)));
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

// FUNCTION: 0x009827C0 GASPrototype<GASObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009828C0
GASFunctionProto::GASFunctionProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor,
                                   bool initFuncs)
    : GASPrototype<GASObject>(psc, prototype, constructor)
{
    if (initFuncs)
        InitFunctionMembers(psc, g_gasFunctionProtoFunctionTable, prototype);
}

// FUNCTION: 0x009826E0 GASPrototype<GASObject,GASEnvironment>::GASPrototype
