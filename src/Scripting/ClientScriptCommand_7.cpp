#include "ClientScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "CClientExoApp.h"
#include "SmartData/Attribute.h"
#include <xmmintrin.h>
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include "CCArea.h"

class Orders {
public:
    void UseAbility(unsigned int id, void* arr, int unused, void* ev, float* vec);
};

class GameModeController {
public:
    int GetGameMode();
    char pad0[0xac];
    Orders* orders;
};



__declspec(align(16)) struct AlignedVec {
    float x, y, z, w;
};

class CCModule {
public:
    int pad0;
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;   // +0x4
};



extern CClientExoApp* g_clientExoApp;

struct Vec4 {
    float x, y, z, w;
};



class CCObject {
public:
    virtual void vslot00();
    int pad0[0x43];
    __m128 pos;
    int pad1[(0x254 - 0x130) / 4];
    int unk254;
    CCArea* Area();
};


extern float g_lineOfSightEyeHeight;

class ItemLocation {
public:
    unsigned int GetItemAt(int* index);
    static int s_invalidLocation;
};

class GameObject {
public:
    virtual void vslot00();
    virtual void vslot04();
    virtual void vslot08();
    virtual void vslot0C();
    virtual unsigned int vslot10();
    virtual void vslot14();
    virtual void vslot18();
    virtual void vslot1C();
    virtual void vslot20();
    virtual unsigned int vslot24();
    char pad0[0x10];
    unsigned char type;   // +0x14
};


extern CClientExoApp* g_clientExoApp;

// From src/Scripting/0x006D4480_ClientScriptCommand_PERFORMABILITY.cpp
// FUNCTION: 0x006D4480
int ClientScriptCommand::PERFORMABILITY(int commandId, int argumentCount)
{
    AlignedVec vec;
    vec.x = 0.0f;
    vec.y = 0.0f;
    vec.z = 0.0f;
    int id = 0;
    void* arr = (void*)0xffffffff;
    void* ev = (void*)0xffffffff;
    if (g_VirtualMachine->StackPopObject((int *)&arr) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopInteger(&id) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject((int *)&ev) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopVector(&vec.x) == 0)
        return -0x27f;
    GameModeController* gmc = g_clientExoApp->gameModeController;
    if (gmc != 0) {
        if (gmc->GetGameMode() != 0) {
            g_clientExoApp->gameModeController->orders->UseAbility(id, arr, -1, ev, &vec.x);
        }
    }
    return 0;
}

// From src/Scripting/0x006D8C10_ClientScriptCommand_GETMODULE.cpp
// FUNCTION: 0x006D8C10
int ClientScriptCommand::GETMODULE(int commandId, int argumentCount)
{
    int obj = -1;
    CCModule* m = g_clientExoApp->GetModule();
    if (m != 0) {
        obj = m->attr.Get();
    }
    int r = g_VirtualMachine->StackPushObject(obj);
    return r != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D8EF0_ClientScriptCommand_CHECKLINEOFSIGHTOBJECT.cpp
// FUNCTION: 0x006D8EF0
int ClientScriptCommand::CHECKLINEOFSIGHTOBJECT(int commandId, int argumentCount)
{
    int idA;
    int idB;
    Vec4 vB;
    Vec4 vA; vA.x = 0; vA.y = 0; vA.z = 0; vB.x = 0; vB.y = 0; vB.z = 0;
    int los = 0;
    if (g_VirtualMachine->StackPopObject(&idA) == 0)
        return -0x27f;
    if (g_VirtualMachine->StackPopObject(&idB) == 0)
        return -0x27f;
    CGameObject *a, *b; a = g_clientExoApp->GetGameObjectById(idA); b = g_clientExoApp->GetGameObjectById(idB);
    if (a != 0 && ((CCObject*)a->vf18()) != 0 && b != 0 && ((CCObject*)b->vf18()) != 0) {
        CCArea* area = ((CCObject*)a->vf18())->Area();
        *(__m128*)&vA = ((CCObject*)a->vf18())->pos;
        if (area != 0 && area->CGameObject_data.Get() != ((CCObject*)b->vf18())->unk254) return g_VirtualMachine->StackPushInteger(0) != 0 ? 0 : -0x27e;
        {
            *(__m128*)&vB = ((CCObject*)b->vf18())->pos;
            if (area != 0) {
                vA.z = vA.z + g_lineOfSightEyeHeight;
                vB.z = vB.z + g_lineOfSightEyeHeight;
                los = area->LineOfSight(&vA, &vB, 0, -1, 0x24);
            }
        }
    }
    return g_VirtualMachine->StackPushInteger(los) != 0 ? 0 : -0x27e;
}

// From src/Scripting/0x006D95E0_ClientScriptCommand_GETMONEY.cpp
// FUNCTION: 0x006D95E0
int ClientScriptCommand::GETMONEY(int commandId, int argumentCount)
{
    void* obj;
    int value = 0;
    if (g_VirtualMachine->StackPopObject((int *)&obj) == 0)
        return -0x27f;
    GameObject* go = (GameObject*)g_clientExoApp->GetGameObjectById((int)obj);
    if (go == 0)
        goto push;
    if (go->type == 6) {
        unsigned int p = go->vslot10();
        if (p == 0)
            goto push;
        value = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0xbf0))->Get() + 0x28))->Get() + 0x90))->Get();
    } else {
        if (go->type != 0x0a)
            goto push;
        unsigned int p = go->vslot24();
        if (p == 0)
            goto push;
        unsigned int item = ((ItemLocation*)((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(p + 0x678))->Get())->GetItemAt(&ItemLocation::s_invalidLocation);
        if (item == 0 || *(short*)(item + 0x464) != 0x11)
            goto push;
        value = ((SmartData::Attribute<unsigned int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification>*)(item + 0x5f0))->Get();
    }
push:
    return g_VirtualMachine->StackPushInteger(value) != 0 ? 0 : -0x27e;
}
