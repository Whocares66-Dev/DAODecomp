#include "ScriptCommand.h"
#include "ECBase/ECString.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include "EclipseGame.h"
#include <xmmintrin.h>
#include "SmartData/Attribute.h"

class OnlineFeatures;



class OnlineFeatures {
public:
    void SendOnlineTelemetry(int a, int b, ECBase::ECString* s, int c);
};

class CCObject;

__declspec(align(16)) class Vector3 {
public:
    float x, y, z, w;
    static Vector3* Normalized(Vector3* out, const Vector3* v);
};

__declspec(align(16)) class CCObject {
public:
    virtual void vf0();
    virtual void vf1();
    virtual void vf2();
    virtual void vf3();
    virtual void vf4();
    virtual void vf5();
    virtual void* vf6();
    virtual void vf7();
    virtual void vf8();
    virtual void vf9();
    virtual void vf10();
    virtual void vf11();
    virtual void vf12();
    virtual void vf13();
    virtual void vf14();
    virtual void vf15();
    virtual void vf16();
    virtual void vf17();
    virtual void vf18();
    virtual void vf19();
    virtual void vf20();
    virtual void vf21();
    virtual void vf22();
    virtual void vf23();
    virtual void vf24();
    virtual void vf25();
    virtual void vf26();
    virtual void vf27();
    virtual void vf28();
    virtual void vf29();
    virtual void SetFacingAngle(float angle);
    int pad0[(0x120 - 4 - 0x10) / 4];
    Vector3 position;
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
};



void __cdecl SetFacing(CCObject* param_1, Vector3* param_2);
extern CClientExoApp* g_clientExoApp;

class EngineStructure {
public:
    virtual ~EngineStructure() {}
    char pad0[0x28 - 4];
    int objectId;
};

class CClientOptions {
public:
    int pad0[0x2A];
    SmartData::Attribute<int, SmartData::NoMemberLookup, SmartData::InternalStorage, SmartData::ObserverNotification> attr;
};



extern CClientOptions* g_ClientOptions;

// From src/Scripting/0x00652170_ScriptCommand_SENDTELEMTRY.cpp
// FUNCTION: 0x00652170
int ScriptCommand::SENDTELEMTRY(int, int)
{
    ECBase::ECString s;
    int a;
    int b;
    if (g_pVirtualMachine->StackPopInteger(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&b) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (EclipseGame::Get() != 0)
        EclipseGame::Get()->GetOnlineFeatures()->SendOnlineTelemetry(a, b, &s, 0);
    return 0;
}

// From src/Scripting/0x00655790_ScriptCommand_SETFACINGOBJECT.cpp
// FUNCTION: 0x00655790
int ScriptCommand::SETFACINGOBJECT(int, int argc)
{
    Vector3 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    int id1;
    int id2;
    int flag;
    if (g_pVirtualMachine->StackPopObject(&id1) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&id2) == 0)
        return -639;
    flag = 1;
    if (argc > 2) {
        if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
            return -639;
    }
    CCObject* a = (CCObject*)g_clientExoApp->GetGameObjectById(id1);
    CCObject* b = (CCObject*)g_clientExoApp->GetGameObjectById(id2);
    if (a != 0 && a->vf6() != 0 && b != 0 && b->vf6() != 0) {
        CCObject* self = (CCObject*)a->vf6();
        CCObject* other = (CCObject*)b->vf6();
        if (self != 0 && self->vf6() != 0 && other != 0 && other->vf6() != 0) {
            __m128 d = _mm_sub_ps(_mm_load_ps(&other->position.x), _mm_load_ps(&self->position.x));
            _mm_store_ps(&v.x, d);
            Vector3 tmp;
            Vector3* n = Vector3::Normalized(&tmp, &v);
            _mm_store_ps(&v.x, _mm_load_ps(&n->x));
            if (flag == 0) {
                tmp.x = -v.x;
                tmp.y = -v.y;
                tmp.z = -v.z;
                _mm_store_ps(&v.x, _mm_load_ps(&tmp.x));
            }

            SetFacing(self, &v);
        }
    }
    return 0;
}

// From src/Scripting/0x00659030_ScriptCommand_GETEVENTTARGET.cpp
// FUNCTION: 0x00659030
int ScriptCommand::GETEVENTTARGET(int, int)
{
    EngineStructure* s;
    if (g_pVirtualMachine->StackPopEngineStructure(0, (void **)&s) == 0)
        return -639;
    int id = s->objectId;
    if (g_pVirtualMachine->StackPushObject(id) == 0)
        return -638;
    if (s != 0)
        delete s;
    return 0;
}

// From src/Scripting/0x00666B10_ScriptCommand_GETGAMEPLOTASSIST.cpp
// FUNCTION: 0x00666B10
int ScriptCommand::GETGAMEPLOTASSIST(int, int)
{
    int v = g_ClientOptions->attr.Get();
    int r = g_pVirtualMachine->StackPushInteger(v);
    return (r != 0) ? 0 : -638;
}
