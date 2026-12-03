#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "LockerUploadRequest.h" // verified class header (tools/adopt.py)
#include "EclipseGame.h"
#include "Math/Vector3.h"
#include "Math/Vector4f.h"
#include "CClientExoApp.h"
#include "CCObject.h"
#include "OnlineFeatures.h"

// By-value 16-byte position helper: the argument copies decide the load order.
struct PositionCopy
{
    float x, y, z, w;
    __forceinline PositionCopy()
    {
    }
    __forceinline PositionCopy(const PositionCopy &v)
    {
        *(__m128 *)this = *(__m128 *)&v;
    }
};

__forceinline PositionCopy Subtract(PositionCopy b, PositionCopy a)
{
    __declspec(align(16)) PositionCopy d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&b, *(__m128 *)&a);
    return d;
}

class EngineStructure
{
  public:
    virtual void Release(int flags);
    int unk4[8];
    int effectType;
    int unk28[8];
    int isExpired;
};

// From src/Scripting/0x00655A50_ScriptCommand_GETDISTANCEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655A50
int ScriptCommand::GETDISTANCEBETWEENOBJECTS(int, int)
{
    float dist = -1.0f;
    int id1;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -0x27f;
    int id2;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -0x27f;
    CCObject *o1 = (CCObject *)g_clientExoApp->GetGameObjectById(id1);
    CCObject *o2 = (CCObject *)g_clientExoApp->GetGameObjectById(id2);
    if (o1 != 0 && o1->AsObject() != 0 && o2 != 0 && o2->AsObject() != 0)
    {
        o1 = (CCObject *)o1->AsObject();
        o2 = (CCObject *)o2->AsObject();
        if (o1 != 0 && o2 != 0 && o1->AsObject() != 0 && o2->AsObject() != 0)
        {
            __declspec(align(16)) Math::Vector4f diff;
            *(__m128 *)&diff = *(__m128 *)&Subtract(*(PositionCopy *)&o2->position, *(PositionCopy *)&o1->position);
            dist = Vector3::Magnitude(*(Vector3 *)&diff);
        }
    }
    return g_pVirtualMachine->StackPushFloat(dist) ? 0 : -0x27e;
}

// From src/Scripting/0x0065D290_ScriptCommand_GETEFFECTVALID.cpp
// FUNCTION: 0x0065D290
int ScriptCommand::GETEFFECTVALID(int, int)
{
    EngineStructure *p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(3, (void **)(int *)&p) == 0)
        return -639;
    int r = 1;
    if (p == 0 || p->effectType == 0 || p->isExpired == 1)
        r = 0;
    if (g_pVirtualMachine->StackPushInteger(r) == 0)
        return -638;
    if (p != 0)
        p->Release(1);
    return 0;
}

// From src/Scripting/0x0066C580_ScriptCommand_UPLOADSCREENSHOT.cpp
// FUNCTION: 0x0066C580
int ScriptCommand::UPLOADSCREENSHOT(int, int)
{
    int tmp = 0;
    ECBase::ECString a;
    ECBase::ECString b;
    ECBase::ECString c;
    if (g_pVirtualMachine->StackPopString(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&c) == 0)
        return -639;
    if (EclipseGame::Get() != 0)
    {
        LockerUploadRequest req;
        req.fileName = a;
        req.category = 0;
        req.description = c;
        req.overwrite = true;
        req.silent = true;
        EclipseGame::Get()->GetOnlineFeatures()->QueueLockerUpload(req);
    }
    return 0;
}
