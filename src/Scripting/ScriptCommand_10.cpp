#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "LockerUploadRequest.h" // verified class header (tools/adopt.py)
#include "EclipseGame.h"

struct Vector3
{
    float x, y, z, w;
    __forceinline Vector3()
    {
    }
    __forceinline Vector3(const Vector3 &v)
    {
        *(__m128 *)this = *(__m128 *)&v;
    }
    __forceinline Vector3 &operator=(const Vector3 &v)
    {
        *(__m128 *)this = *(__m128 *)&v;
        return *this;
    }
    static float Magnitude(const Vector3 &v);
};

class CClientExoApp
{
  public:
    unsigned int GetGameObjectById(int id);
};

extern CClientExoApp *g_clientExoApp;

class CCObject
{
  public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual void vslot10();
    virtual void vslot14();
    virtual int vf6();
};

__forceinline Vector3 Subtract(Vector3 b, Vector3 a)
{
    __declspec(align(16)) Vector3 d;
    *(__m128 *)&d = _mm_sub_ps(*(__m128 *)&b, *(__m128 *)&a);
    return d;
}

class EngineStructure
{
  public:
    virtual void Release(int flags);
    int unk4[8];
    int unk24;
    int unk28[8];
    int unk48;
};

class OnlineFeatures
{
  public:
    int QueueLockerUpload(LockerUploadRequest req);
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
    if (o1 != 0 && o1->vf6() != 0 && o2 != 0 && o2->vf6() != 0)
    {
        o1 = (CCObject *)o1->vf6();
        o2 = (CCObject *)o2->vf6();
        if (o1 != 0 && o2 != 0 && o1->vf6() != 0 && o2->vf6() != 0)
        {
            __declspec(align(16)) Vector3 diff;
            *(__m128 *)&diff = *(__m128 *)&Subtract(*(Vector3 *)((char *)o2 + 0x120), *(Vector3 *)((char *)o1 + 0x120));
            dist = Vector3::Magnitude(diff);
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
    if (p == 0 || p->unk24 == 0 || p->unk48 == 1)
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
