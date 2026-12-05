// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR
#include "gfx/GFxAsBroadcaster.h"

// FUNCTION: 0x009A46A0
void GASAsBroadcasterProto::GlobalCtor(const GASFnCall &fn)
{
    if (fn.ThisPtr && fn.ThisPtr->GetObjectType() == GASObject::Object_AsBroadcaster &&
        !fn.ThisPtr->IsBuiltinPrototype())
    {
        GPtr<GASAsBroadcaster> ab = static_cast<GASAsBroadcaster *>(fn.ThisPtr);
        fn.Result->SetAsObject(ab);
    }
    else
        fn.Result->SetNull();
}

// FUNCTION: 0x009A4840
GASAsBroadcasterCtorFunction::GASAsBroadcasterCtorFunction(GASStringContext *context)
    : GASCFunctionObject(GASAsBroadcasterProto::GlobalCtor)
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

// AsBroadcaster.initialize(obj)
// FUNCTION: 0x009A4A20
void GASAsBroadcasterCtorFunction::Initialize(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GASObjectInterface *pobj = fn.Arg(0).ToObjectInterface(fn.Env);
        fn.Result->SetUndefined();
        GASAsBroadcaster::Initialize(fn.Env->GetSC(), pobj);
    }
}

// FUNCTION: 0x009A4CD0
GASObject *GASAsBroadcasterCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASAsBroadcaster(penv);
}

// FUNCTION: 0x009A4D40
GASFunctionRef GASAsBroadcasterCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASAsBroadcasterCtorFunction(&sc));
    GPtr<GASObject> proto = *new GASAsBroadcasterProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor);
    gc->SetPrototype(GASBuiltin_AsBroadcaster, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_AsBroadcaster), GASValue(ctor));
    return ctor;
}

const GASNameFunction GASAsBroadcasterCtorFunction::StaticFunctionTable[] = {
    {"initialize", &GASAsBroadcasterCtorFunction::Initialize}, {0, 0}};
