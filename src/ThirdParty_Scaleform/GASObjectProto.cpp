// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAction.h"
#include "gfx/GFxObjectProto.h"
#include "gfx/GFxCharacter.h"
#include "gfx/GFxArray.h"

template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *, GASObject *, const GASFunctionRef &);
template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *, GASObject *);
template <> GASPrototype<GASObject>::GASPrototype(GASStringContext *, const GASFunctionRef &);
template <> void GASPrototype<GASObject>::InitFunctionMembers(GASStringContext *, const GASNameFunction *, GASObject *);

extern const GASNameFunction DAT_00B4F618[];
extern const GASNameFunction DAT_00B4EB80[];

// FUNCTION: 0x0099AEB0
void GASObjectProto::AddProperty(const GASFnCall &fn)
{
    if (fn.NArgs >= 2)
    {
        GASString name = fn.Arg(0).ToString(fn.Env);
        GASFunctionRef getter = fn.Arg(1).ToFunction(fn.Env);
        if (!getter.IsNull())
        {
            GASFunctionRef setter;
            if (fn.NArgs >= 3)
            {
                UByte type = fn.Arg(2).GetType();
                if (type == GASValue::FUNCTION || type == GASValue::FUNCTION_11)
                    setter = fn.Arg(2).ToFunction(fn.Env);
            }
            GASValue property(getter, setter);
            fn.ThisPtr->SetMemberRaw(fn.Env->GetSC(), name, property, GASPropFlags());
            fn.Result->SetBool(true);
        }
        else
            fn.Result->SetBool(false);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B010
void GASObjectProto::HasOwnProperty(const GASFnCall &fn)
{
    fn.Result->SetBool(fn.ThisPtr->HasMember(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env), false));
}

// FUNCTION: 0x0099B080
void GASObjectProto::Watch(const GASFnCall &fn)
{
    if (fn.NArgs >= 2)
    {
        GASFunctionRef callback = fn.Arg(1).ToFunction(fn.Env);
        if (!callback.IsNull())
        {
            GASValue userData;
            if (fn.NArgs >= 3)
                userData = fn.Arg(2);
            fn.Result->SetBool(fn.ThisPtr->Watch(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env), callback, userData));
        }
        else
            fn.Result->SetBool(false);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B190
void GASObjectProto::Unwatch(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
        fn.Result->SetBool(fn.ThisPtr->Unwatch(fn.Env->GetSC(), fn.Arg(0).ToString(fn.Env)));
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B210
void GASObjectProto::IsPropertyEnumerable(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GASString name = fn.Arg(0).ToString(fn.Env);
        bool result = fn.ThisPtr->HasMember(fn.Env->GetSC(), name, false);
        if (result)
        {
            GASMember member;
            fn.ThisPtr->FindMember(fn.Env->GetSC(), name, &member);
            if (member.GetMemberFlags().GetDontEnum())
                result = false;
        }
        fn.Result->SetBool(result);
    }
    else
        fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B2E0
void GASObjectProto::IsPrototypeOf(const GASFnCall &fn)
{
    if (fn.NArgs >= 1 && !fn.ThisPtr->IsASCharacter())
    {
        const GASObject *prototype = static_cast<GASObject *>(fn.ThisPtr);
        GASObjectInterface *object = fn.Arg(0).ToObjectInterface(fn.Env);
        if (object)
        {
            fn.Result->SetBool(object->InstanceOf(fn.Env, prototype, false));
            return;
        }
    }
    fn.Result->SetBool(false);
}

// FUNCTION: 0x0099B360
void GASObjectProto::ToString(const GASFnCall &fn)
{
    if (fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_Function)
    {
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_typeFunction_));
        return;
    }
    switch (fn.ThisPtr->GetObjectType())
    {
    case GASObjectInterface::Object_Sprite:
    case GASObjectInterface::Object_Button:
    case GASObjectInterface::Object_TextField:
    case GASObjectInterface::Object_Video:
        fn.Result->SetString(GASValue(static_cast<GFxASCharacter *>(fn.ThisPtr)).GetCharacterNamePath(fn.Env));
        break;
    default:
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_objectObject_));
        break;
    }
}

// FUNCTION: 0x0099B440
void GASObjectProto::ValueOf(const GASFnCall &fn)
{
    fn.Result->SetAsObjectInterface(fn.ThisPtr);
}

// Registers or removes a class by name after validating its arguments.
// FUNCTION: 0x0099B460
void GASObjectCtorFunction::RegisterClass(const GASFnCall &fn)
{
    fn.Result->SetBool(false);
    if (fn.NArgs < 2)
    {
        fn.Env->LogScriptError("Error: Too few parameters for Object.registerClass (%d)", fn.NArgs);
        return;
    }
    GASGlobalContext *context = fn.Env->GetGC();
    GASString name = fn.Arg(0).ToString(fn.Env);
    if (fn.Arg(1).IsFunction())
    {
        GASFunctionRef constructor = fn.Arg(1).ToFunction(fn.Env);
        bool registered = context->RegisterClass(fn.Env->GetSC(), name, constructor);
        fn.Result->SetBool(registered);
    }
    else if (fn.Arg(1).GetType() == GASValue::NULLTYPE)
    {
        bool unregistered = context->UnregisterClass(fn.Env->GetSC(), name);
        fn.Result->SetBool(unregistered);
    }
    else
    {
        GASString second = fn.Arg(1).ToString(fn.Env);
        fn.Env->LogScriptError("Error: Second parameter of Object.registerClass(%s, %s) "
                               "should be function or null\n",
                               name.ToCStr(), second.ToCStr());
    }
}

struct Ref
{
    int pad[4];
    unsigned hash;
};
struct Obj
{
    int next;
    Ref *ref;
    int payload[4];
    Obj(const Obj &);
};
struct ScaleformThing
{
    void Destroy();
};
struct Table
{
    int count;
    unsigned mask;
    Obj entries[1];
};
struct HashTable
{
    Table *table;
    void FUN_0099BB80(Ref **key);
};

// FUNCTION: 0x0099CDA0
void GASObjectProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        const GASValue &arg = fn.Arg(0);
        GASValue result;
        if (arg.IsNumber())
            result = GASValue(arg.ToNumber(fn.Env));
        else if (arg.IsBoolean())
            result = GASValue(arg.ToBool(fn.Env));
        else if (arg.IsString())
            result = GASValue(arg.ToString(fn.Env));
        else if (arg.IsObject() || arg.IsCharacter())
            result = arg;
        if (!result.IsUndefined())
        {
            *fn.Result = result;
            return;
        }
    }
    GPtr<GASObject> obj;
    if (fn.ThisPtr)
        obj = static_cast<GASObject *>(fn.ThisPtr);
    else
        obj = *new GASObject(fn.Env);
    GASFunctionRef ctor = fn.Env->GetConstructor(GASBuiltin_Object);
    obj->Set_constructor(fn.Env->GetSC(), ctor);
    fn.Result->SetAsObject(obj);
}

// FUNCTION: 0x0099D600
GASObjectCtorFunction::GASObjectCtorFunction(GASStringContext *psc) : GASCFunctionObject(GASObjectProto::GlobalCtor)
{
    int i = 0;
    if (StaticFunctionTable[i].Name)
    {
        GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                           GASPropFlags::PropFlag_DontEnum);
        do
        {
            SetMemberRaw(psc, psc->CreateConstString(StaticFunctionTable[i].Name),
                         GASValue(StaticFunctionTable[i].Function), flags);
            i++;
        } while (StaticFunctionTable[i].Name);
    }
}

// FUNCTION: 0x0099DC30
template <>
GASPrototype<GASObject>::GASPrototype(GASStringContext *psc, GASObject *pprototype)
    : GASObject(psc, pprototype), pInterfaces(0)
{
}

// FUNCTION: 0x0099DD30
GASObjectProto::GASObjectProto(GASStringContext *sc, GASObject *prototype, const GASFunctionRef &constructor)
    : GASPrototype<GASObject>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, DAT_00B4F618, prototype);
}

// FUNCTION: 0x0099DD80
GASObjectProto::GASObjectProto(GASStringContext *sc, GASObject *prototype) : GASPrototype<GASObject>(sc, prototype)
{
    InitFunctionMembers(sc, DAT_00B4F618, prototype);
}

// FUNCTION: 0x0099DDC0
GASObjectProto::GASObjectProto(GASStringContext *sc, const GASFunctionRef &constructor)
    : GASPrototype<GASObject>(sc, constructor)
{
    InitFunctionMembers(sc, DAT_00B4F618);
}

// FUNCTION: 0x009828C0
GASFunctionProto::GASFunctionProto(GASStringContext *psc, GASObject *prototype, const GASFunctionRef &constructor,
                                   bool initFuncs)
    : GASPrototype<GASObject>(psc, prototype, constructor)
{
    if (initFuncs)
        InitFunctionMembers(psc, DAT_00B4EB80, prototype);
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

// FUNCTION: 0x009827C0 GASPrototype<GASObject,GASEnvironment>::~GASPrototype
template GASPrototype<GASObject, GASEnvironment>::~GASPrototype();

// FUNCTION: 0x009CB2C0 GASPrototype<GASObject,GASEnvironment>::SetConstructor
template bool GASPrototype<GASObject, GASEnvironment>::SetConstructor(GASStringContext *, const GASValue &);

// FUNCTION: 0x00980D20 GASObjectInterface::Set_constructor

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

// FUNCTION: 0x0099D700 GASPrototype<GASObject,GASEnvironment>::InitFunctionMembers

const GASNameFunction DAT_00B4EB80[] = {{"apply", &GASFunctionProto::Apply}, {"call", &GASFunctionProto::Call}, {0, 0}};

const GASNameFunction DAT_00B4F618[] = {{"addProperty", &GASObjectProto::AddProperty},
                                        {"hasOwnProperty", &GASObjectProto::HasOwnProperty},
                                        {"watch", &GASObjectProto::Watch},
                                        {"unwatch", &GASObjectProto::Unwatch},
                                        {"isPropertyEnumerable", &GASObjectProto::IsPropertyEnumerable},
                                        {"isPrototypeOf", &GASObjectProto::IsPrototypeOf},
                                        {"toString", &GASObjectProto::ToString},
                                        {"valueOf", &GASObjectProto::ValueOf},
                                        {0, 0}};

const GASNameFunction GASObjectCtorFunction::StaticFunctionTable[] = {
    {"registerClass", &GASObjectCtorFunction::RegisterClass}, {0, 0}};
