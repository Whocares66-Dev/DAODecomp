// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxStringObject.h"

// FUNCTION: 0x009B4AB0
void GASStringCtorFunction::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObjectInterface::Object_String &&
        !fn.ThisPtr->IsBuiltinPrototype())
    {
        // "new String(x)": the receiver keeps the value, which is also returned.
        GASStringObject *self = static_cast<GASStringObject *>(fn.ThisPtr);
        GASValue value(fn.NArgs > 0 ? fn.Arg(0) : GASValue(fn.Env->GetBuiltin(GASBuiltin_empty_)));
        self->SetValue(fn.Env, value);
        *fn.Result = value;
    }
    else if (fn.NArgs == 0)
        fn.Result->SetString(fn.Env->GetBuiltin(GASBuiltin_empty_));
    else
        fn.Result->SetString(fn.Arg(0).ToString(fn.Env));
}

// FUNCTION: 0x009B53A0
GASStringCtorFunction::GASStringCtorFunction(GASStringContext *context) : GASCFunctionObject(GlobalCtor)
{
    GASStringContext *__restrict saved = context;
    GASObjectInterface *__restrict object = this;
    for (int i = 0; StaticFunctionTable[i].Name; ++i)
    {
        const GASPropFlags flags(GASPropFlags::PropFlag_ReadOnly | GASPropFlags::PropFlag_DontDelete |
                                 GASPropFlags::PropFlag_DontEnum);
        object->SetConstMemberRaw(saved, StaticFunctionTable[i].Name, GASValue(StaticFunctionTable[i].Function), flags);
    }
}

// String.fromCharCode
// FUNCTION: 0x009B5450
void GAS_StringFromCharCode(const GASFnCall &fn)
{
    GFxString result;
    for (int i = 0; i < fn.NArgs; ++i)
    {
        UInt32 ch = (UInt32)fn.Arg(i).ToNumber(fn.Env);
        result.AppendChar(ch);
    }
    fn.Result->SetString(fn.Env->CreateString(result));
}

// FUNCTION: 0x009B5700
GASObject *GASStringCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    GASStringObject *pobj = new GASStringObject(penv);
    pobj->SetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin_length), GASValue(GASValue::UNSET));
    return pobj;
}

// FUNCTION: 0x009B5AB0
GASFunctionRef GASStringCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASStringCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASStringProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_String, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_String), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASStringCtorFunction::StaticFunctionTable[] = {{"fromCharCode", &GAS_StringFromCharCode},
                                                                      {0, 0}};
