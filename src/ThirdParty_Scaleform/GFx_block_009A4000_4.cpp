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

// From src/ThirdParty_Scaleform/0x009A44B0_GASAsBroadcaster_BroadcastMessage.cpp
// FUNCTION: 0x009A44B0
bool GASAsBroadcaster::BroadcastMessage
    (GASEnvironment* penv, GASObjectInterface* pthis, const GASString& eventName, int nArgs, int firstArgBottomIndex)
{
    if (!pthis)
        return false;

    GASValue listenersVal;
    if (pthis->GetMemberRaw(penv->GetSC(), penv->GetBuiltin(GASBuiltin__listeners), &listenersVal))
    {
        GASObject* pobj = listenersVal.ToObject(penv);
        if (pobj && pobj->GetObjectType() == GASObjectInterface::Object_Array)
        {
            GPtr<GASArrayObject> plistenerArr = static_cast<GASArrayObject*>(pobj);
            for (UInt i = 0, n = (UInt)plistenerArr->GetSize(); i < n; ++i)
            {
                GASValue* pelem = plistenerArr->GetElementPtr(i);
                if (pelem)
                {
                    GASObjectInterface* plistener = pelem->ToObjectInterface(penv);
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

// From src/ThirdParty_Scaleform/0x009A5F20_FUN_009A5F20.cpp
// FUNCTION: 0x009A5F20
static void GFxObject_GetRectangleProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxRectangle_NumProperties])
{
    GASStringContext* psc = penv->GetSC();
    pobj->GetConstMemberRaw(psc, "x", &params[GFxRectangle_X]);
    pobj->GetConstMemberRaw(psc, "y", &params[GFxRectangle_Y]);
    pobj->GetConstMemberRaw(psc, "width", &params[GFxRectangle_Width]);
    pobj->GetConstMemberRaw(psc, "height", &params[GFxRectangle_Height]);
}

void Emit_GFxObject_GetRectangleProperties(GASEnvironment *penv, GASObject *pobj, GASValue params[GFxRectangle_NumProperties])
{
    GFxObject_GetRectangleProperties(penv, pobj, params);
}

// From src/ThirdParty_Scaleform/0x009A67B0_GFxRectangle_GetSize.cpp
// FUNCTION: 0x009A67B0 GFxRectangle_GetSize
static GASValue GFxRectangle_GetSize(GASEnvironment* penv, GASRect r)
{
    GPtr<GASPointObject> pt = *new GASPointObject(penv);
    pt->SetProperties(penv, GASPoint(r.Width(), r.Height()));
    return GASValue(pt);
}

bool GASRectangleObject::GetMember(GASEnvironment *penv, const GASString &name, GASValue* val)
{
    GASRect r;
    GetProperties(penv, r);
    *val = GFxRectangle_GetSize(penv, r);
    return true;
}

// From src/ThirdParty_Scaleform/0x009A6820_FUN_009A6820.cpp
// FUNCTION: 0x009A6820
static void FUN_009A6820(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    GASObject* o = val.ToObject(penv);
    if (o)
    {
        GASPoint pt;
        GFxObject_GetPointProperties(penv, o, pt);
        r.SetSize(pt.x, pt.y);
    }
}

void Keep_Caller(GASEnvironment* penv, const GASValue& val, GASRect& r)
{
    FUN_009A6820(penv, val, r);
}
