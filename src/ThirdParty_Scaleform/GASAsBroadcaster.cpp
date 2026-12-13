// FLAGS: /O2 /Ob1 /Oy /GS /Gy /GF /MT /GR /DWIN32 /DNDEBUG /D_WINDOWS
#include "gfx/GFxValue.h"
#include "gfx/GFxAsBroadcaster.h"
#include "gfx/GFxArray.h"
#include "gfx/GFxFunction.h"
#include "gfx/GFxAction.h"
#include "gfx/GRefCount.h"
#include "gfx/GFxLog.h"
#include "gfx/GFxNumber.h"
#include "gfx/GUTF8Util.h"
#include "gfx/GFxPoint.h"
#include "gfx/GFxRectangle.h"

// Emits GASAsBroadcaster::GetObjectType (returns Object_AsBroadcaster = 0x23,
// GASObjectInterface slot 2).

extern const GASNameFunction g_gasAsBroadcasterFunctionTable[];

// FUNCTION: 0x009A4120
void GASAsBroadcaster::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_AsBroadcaster));
}

// FUNCTION: 0x009A4170
bool GASAsBroadcaster::InitializeProto(GASStringContext *psc, GASObjectInterface *pobj)
{
    if (!pobj)
        return false;
    for (int i = 0; g_gasAsBroadcasterFunctionTable[i].Name; i++)
        pobj->SetConstMemberRaw(psc, g_gasAsBroadcasterFunctionTable[i].Name,
                                GASValue(g_gasAsBroadcasterFunctionTable[i].Function),
                                GASPropFlags(GASPropFlags::PropFlag_DontEnum));
    return true;
}

// FUNCTION: 0x009A4200
bool GASAsBroadcaster::InitializeInstance(GASStringContext *psc, GASObjectInterface *pobj)
{
    if (!pobj)
        return false;
    GPtr<GASArrayObject> plisteners(new GASArrayObject(psc), GPtr<GASArrayObject>::Adopt);
    pobj->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin__listeners), GASValue(plisteners.GetPtr()),
                       GASPropFlags(GASPropFlags::PropFlag_DontEnum));
    return true;
}

static inline GASArrayObject *AsListenerArray(GASObject &object)
{
    if (object.GetObjectType() != GASObjectInterface::Object_Array)
        return 0;
    return static_cast<GASArrayObject *>(&object);
}

// FUNCTION: 0x009A42A0
bool GASAsBroadcaster::AddListener(GASEnvironment *penv, GASObjectInterface *pthis, GASObjectInterface *plistener)
{
    if (!pthis || !plistener)
        return false;

    GASValue listenersVal;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin__listeners), &listenersVal))
    {
        GASObject *object = listenersVal.ToObject(penv);
        GASArrayObject *array;
        if (object && (array = AsListenerArray(*object)))
        {
            GPtr<GASArrayObject> listeners = array;
            for (UInt i = 0, n = (UInt)listeners->GetSize(); i < n; ++i)
            {
                GASValue *element = listeners->GetElementPtr(i);
                if (element && element->ToObjectInterface(penv) == plistener)
                    return false;
            }
            GASValue newListener;
            newListener.SetAsObjectInterface(plistener);
            listeners->PushBack(newListener);
        }
    }
    return true;
}

// FUNCTION: 0x009A43C0
bool GASAsBroadcaster::RemoveListener(GASEnvironment *penv, GASObjectInterface *pthis, GASObjectInterface *plistener)
{
    if (!pthis || !plistener)
        return false;

    GASValue listenersVal;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin__listeners), &listenersVal))
    {
        GASObject *object = listenersVal.ToObject(penv);
        GASArrayObject *array;
        if (object && (array = AsListenerArray(*object)))
        {
            GPtr<GASArrayObject> listeners = array;
            for (int i = listeners->GetSize() - 1; i >= 0; --i)
            {
                GASValue *element = listeners->GetElementPtr(i);
                if (element && element->ToObjectInterface(penv) == plistener)
                {
                    listeners->RemoveElements(i, 1);
                    return false;
                }
            }
        }
    }
    return true;
}

// FUNCTION: 0x009A44B0
bool GASAsBroadcaster::BroadcastMessage(GASEnvironment *penv, GASObjectInterface *pthis, const GASString &eventName,
                                        int nArgs, int firstArgBottomIndex)
{
    if (!pthis)
        return false;

    GASValue listenersVal;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin__listeners), &listenersVal))
    {
        GASObject *object = listenersVal.ToObject(penv);
        GASArrayObject *array;
        if (object && (array = AsListenerArray(*object)))
        {
            GPtr<GASArrayObject> listeners = array;
            for (UInt i = 0, n = (UInt)listeners->GetSize(); i < n; ++i)
            {
                GASValue *element = listeners->GetElementPtr(i);
                if (element)
                {
                    GASObjectInterface *plistener = element->ToObjectInterface(penv);
                    if (plistener)
                    {
                        GPtr<GASObject> pobj;
                        GPtr<GFxASCharacter> pchar;
                        if (element->IsCharacter())
                            pchar = element->ToASCharacter(penv);
                        else
                            pobj = element->ToObject(penv);

                        GASValue methodVal;
                        if (plistener->GetMemberRaw(penv->GetSC(), eventName, &methodVal))
                        {
                            GASFunctionRef method = methodVal.ToFunction(penv);
                            GASValue result;
                            method.Invoke(GASFnCall(&result, plistener, penv, nArgs, firstArgBottomIndex));
                        }
                    }
                }
            }
        }
    }
    return true;
}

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

// FUNCTION: 0x009A4720
void GASAsBroadcasterProto::AddListener(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        GASAsBroadcaster::AddListener(fn.Env, fn.ThisPtr, fn.Arg(0).ToObjectInterface(fn.Env));
        fn.Result->SetBool(true);
    }
}

// FUNCTION: 0x009A4770
void GASAsBroadcasterProto::BroadcastMessage(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
    {
        const GASString eventName = fn.Arg(0).ToString(fn.Env);
        GASAsBroadcaster::BroadcastMessage(fn.Env, fn.ThisPtr, eventName, fn.NArgs - 1, fn.Env->GetTopIndex() - 4);
        fn.Result->SetUndefined();
    }
}

// FUNCTION: 0x009A47F0
void GASAsBroadcasterProto::RemoveListener(const GASFnCall &fn)
{
    if (fn.NArgs >= 1)
        fn.Result->SetBool(GASAsBroadcaster::RemoveListener(fn.Env, fn.ThisPtr, fn.Arg(0).ToObjectInterface(fn.Env)));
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

// FUNCTION: 0x009A4920
bool GASAsBroadcaster::Initialize(GASStringContext *psc, GASObjectInterface *pobj)
{
    InitializeProto(psc, pobj);
    return InitializeInstance(psc, pobj);
}

// FUNCTION: 0x009A4940 std::garray<GASAsBroadcaster::ListenerObject>::resize_impl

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

// FUNCTION: 0x009A4A70 GASAsBroadcaster::GetObjectType

// FUNCTION: 0x009A4A90 GASAsBroadcaster::~GASAsBroadcaster

// FUNCTION: 0x009A4CD0
GASObject *GASAsBroadcasterCtorFunction::CreateNewObject(GASEnvironment *penv) const
{
    return new GASAsBroadcaster(penv);
}

// FUNCTION: 0x009A4B00
GASAsBroadcaster::GASAsBroadcaster(GASEnvironment *env)
{
    commonInit(env);
}

// FUNCTION: 0x009A4B40 GASPrototype<GASAsBroadcaster,GASEnvironment>::GASPrototype

// FUNCTION: 0x009A4D00
GASAsBroadcasterProto::GASAsBroadcasterProto(GASStringContext *sc, GASObject *prototype,
                                             const GASFunctionRef &constructor)
    : GASPrototype<GASAsBroadcaster>(sc, prototype, constructor)
{
    InitFunctionMembers(sc, g_gasAsBroadcasterFunctionTable, prototype);
}

const GASNameFunction g_gasAsBroadcasterFunctionTable[] = {
    {"addListener", &GASAsBroadcasterProto::AddListener},
    {"broadcastMessage", &GASAsBroadcasterProto::BroadcastMessage},
    {"removeListener", &GASAsBroadcasterProto::RemoveListener},
    {0, 0}};

const GASNameFunction GASAsBroadcasterCtorFunction::StaticFunctionTable[] = {
    {"initialize", &GASAsBroadcasterCtorFunction::Initialize}, {0, 0}};

// FUNCTION: 0x009A4D40
GASFunctionRef GASAsBroadcasterCtorFunction::Register(GASGlobalContext *gc)
{
    GASStringContext sc(gc, 8);
    GASFunctionRef ctor(*new GASAsBroadcasterCtorFunction(&sc));
    GPtr<GASObject> proto(new GASAsBroadcasterProto(&sc, gc->GetPrototype(GASBuiltin_Object), ctor),
                          GPtr<GASObject>::Adopt);
    gc->SetPrototype(GASBuiltin_AsBroadcaster, proto);
    gc->pGlobal->SetMemberRaw(&sc, gc->GetBuiltin(GASBuiltin_AsBroadcaster), GASValue(ctor));
    return ctor;
}
