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

// FUNCTION: 0x009A4A70 GASAsBroadcaster::GetObjectType

// FUNCTION: 0x009A4B00
GASAsBroadcaster::GASAsBroadcaster(GASEnvironment *env)
{
    commonInit(env);
}
