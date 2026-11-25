#include <string>
#include "CResRef.h"
#include "Stub.h"
#include "CCCreature.h"
#include "CCObject.h"
#include "CCArea.h"
#include "CClientExoApp.h"
#include "CVirtualMachine.h"
#include "ScriptCommand.h"
#include "SmartData/Attribute.h"
#include <windows.h>
#include <math.h>
#include <xmmintrin.h>



namespace Math { struct __declspec(align(16)) Vector4f { float x, y, z, w; }; }

#pragma pack(push, 1)

#pragma pack(pop)









extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;


// FUNCTION: 0x00669550
int ScriptCommand::CREATEOBJECT(int commandId, int argumentCount)
{
    int a = 0;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    std::wstring resource;
    if (g_pVirtualMachine->StackPopResource((ECBase::ECString *)(&resource)) == 0)
        return -639;
    Stub* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)(&p)) == 0)
        return -639;
    std::wstring name;
    if (g_pVirtualMachine->StackPopString((ECBase::ECString *)(&name)) == 0)
        return -639;
    int active = 1;
    if (g_pVirtualMachine->StackPopInteger(&active) == 0)
        return -639;
    int c4 = 0;
    if (argc > 5) {
        if (g_pVirtualMachine->StackPopInteger(&c4) == 0)
            return -639;
    }
    void* result = (void*)-1;
    CCArea* area = g_clientExoApp->GetControlledCreatureArea();
    if (area) {
        a = (int)(log((double)a) / log(2.0)) + 1;
        __declspec(align(1)) CResRef ref(&resource);
        Math::Vector4f pos;
        pos.x = p->pos[0];
        pos.y = p->pos[1];
        pos.z = p->pos[2];
        CCObject* obj = (CCObject *)(area->CreateObject(a, (ResRef *)(&ref), (const Math::Vector4f *)(&pos)));
        if (obj) {
            Math::Vector4f ori;
            ori.x = p->ori[0];
            ori.y = p->ori[1];
            ori.z = p->ori[2];
            obj->SetOrientation((const __m128 *)(&ori));
            obj->SetActive(active != 0);
            if (name.size != 0)
                obj->SetEventScript(&name);
            CCCreature* c = (CCCreature*)obj->ReturnZero_10();
            if (c && c->creaturePoolRef != 0) {
                c->ResetPooledCreature();
                if (c4 != 0)
                    c->canDiePermanently = c4;
            }
            result = obj->CGameObject_data.Get();
        }
    }
    if (g_pVirtualMachine->StackPushObject(result) == 0)
        return -638;
    {
        if (p) {
            Stub* dead = p;
            dead->NoOp();
            ::operator delete(dead);
            p = 0;
        }
        return 0;
    }
}
