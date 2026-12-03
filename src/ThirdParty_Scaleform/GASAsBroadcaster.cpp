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
GASPrototype<GASAsBroadcaster> *Emit_GASAsBroadcaster(GASStringContext *psc, GASObject *pprototype)
{
    return new GASPrototype<GASAsBroadcaster>(psc, pprototype);
}

extern const GASNameFunction g_gasAsBroadcasterFunctionTable[];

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
    GPtr<GASArrayObject> plisteners = *new GASArrayObject(psc);
    pobj->SetMemberRaw(psc, psc->GetBuiltin(GASBuiltin__listeners), GASValue(plisteners.GetPtr()),
                       GASPropFlags(GASPropFlags::PropFlag_DontEnum));
    return true;
}

// FUNCTION: 0x009A42A0
bool GASAsBroadcaster::AddListener(GASEnvironment *penv, GASObjectInterface *pthis, GASObjectInterface *plistener)
{
    if (!pthis || !plistener)
        return false;

    GASValue listenersVal;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin__listeners), &listenersVal))
    {
        GASObject *pobj = listenersVal.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GPtr<GASArrayObject> plistenerArr = static_cast<GASArrayObject *>(pobj);
            for (UInt i = 0, n = (UInt)plistenerArr->GetSize(); i < n; ++i)
            {
                GASValue *pelem = plistenerArr->GetElementPtr(i);
                if (pelem && pelem->ToObjectInterface(penv) == plistener)
                    return false;
            }
            GASValue newElem;
            newElem.SetAsObjectInterface(plistener);
            plistenerArr->PushBack(newElem);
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
        GASObject *pobj = listenersVal.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GPtr<GASArrayObject> plistenerArr = static_cast<GASArrayObject *>(pobj);
            for (int i = plistenerArr->GetSize() - 1; i >= 0; --i)
            {
                GASValue *pelem = plistenerArr->GetElementPtr(i);
                if (pelem && pelem->ToObjectInterface(penv) == plistener)
                {
                    plistenerArr->RemoveElements(i, 1);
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
        GASObject *pobj = listenersVal.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GPtr<GASArrayObject> plistenerArr = static_cast<GASArrayObject *>(pobj);
            for (UInt i = 0, n = (UInt)plistenerArr->GetSize(); i < n; ++i)
            {
                GASValue *pelem = plistenerArr->GetElementPtr(i);
                if (pelem)
                {
                    GASObjectInterface *plistener = pelem->ToObjectInterface(penv);
                    if (plistener)
                    {
                        GPtr<GASObject> pobj;
                        GPtr<GFxASCharacter> pchar;
                        if (pelem->IsCharacter())
                            pchar = pelem->ToASCharacter(penv);
                        else
                            pobj = pelem->ToObject(penv);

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

// FUNCTION: 0x009A4920
bool GASAsBroadcaster::Initialize(GASStringContext *psc, GASObjectInterface *pobj)
{
    InitializeProto(psc, pobj);
    return InitializeInstance(psc, pobj);
}

// FUNCTION: 0x009A4A70 GASAsBroadcaster::GetObjectType

// FUNCTION: 0x009A4A90 GASAsBroadcaster::~GASAsBroadcaster

// FUNCTION: 0x009A4B00
GASAsBroadcaster::GASAsBroadcaster(GASEnvironment *env)
{
    commonInit(env);
}

// FUNCTION: 0x009A4940 std::garray<GASAsBroadcaster::ListenerObject>::resize_impl

// FUNCTION: 0x009A4120
void GASAsBroadcaster::commonInit(GASEnvironment *penv)
{
    Set__proto__(penv->GetSC(), penv->GetPrototype(GASBuiltin_AsBroadcaster));
}
