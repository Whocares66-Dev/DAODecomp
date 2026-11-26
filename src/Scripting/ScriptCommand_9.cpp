#include "ScriptCommand.h"
#include "CVirtualMachine.h"
#include <windows.h>
#include <xmmintrin.h>
#include "BuyDownloadMessage.h"
#include "EclipseGame.h"

class CClientExoApp {
public:
    int GetObjectById(unsigned int id);
};

extern CClientExoApp* g_clientExoApp;

__declspec(align(16)) struct Vector3 {
    float x;
    float y;
    float z;
    float w;
    static void Normalized(Vector3* out, const Vector3* v);
    static float SignedAngleBetween(void* a, void* b);
};

struct Dir3 {
    float x;
    float y;
    float z;
};

__declspec(align(16)) struct Vec4 {
    float x, y, z, w;
};

class EngineStructure {
public:
    int pad0[4];
    float x;
    float y;
    float z;
    ~EngineStructure();
};

class OnlineFeatures {
public:
    char pad0[0x6d24];
    void* field_6d24;
};



namespace Messages {
bool Send(void* param_1, void* param_2);
}

struct Stub {
    int unk;
    char GetByte_0xC();
    void* GetAddress_0xC();
};

class PartyTactics {
public:
    char pad0[0x5c];
    Stub s5c;
    char pad1[0x6c - 0x60];
    Stub s6c;
    static PartyTactics* Of(int obj);
};

// From src/Scripting/0x00655910_ScriptCommand_GETANGLEBETWEENOBJECTS.cpp
// FUNCTION: 0x00655910
int ScriptCommand::GETANGLEBETWEENOBJECTS(int, int)
{
    int a;
    int b;
    float angle;
    if (g_pVirtualMachine->StackPopObject(&a) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopObject(&b) == 0)
        return -639;
    char* p1 = (char*)g_clientExoApp->GetObjectById(a);
    char* p2 = (char*)g_clientExoApp->GetObjectById(b);
    angle = 0.0f;
    if (p1 != 0 && p2 != 0) {

        struct { Vector3 pa; Vector3 pb; Vector3 dir; } pair;

        pair.pa.x = *(float*)(p1 + 0x120);
        pair.pa.y = *(float*)(p1 + 0x124);
        pair.pa.z = *(float*)(p1 + 0x128);
        pair.pb.x = *(float*)(p2 + 0x120);
        pair.pb.y = *(float*)(p2 + 0x124);
        pair.pb.z = *(float*)(p2 + 0x128);
        *(__m128*)&pair.pb = _mm_sub_ps(*(__m128*)&pair.pa, *(__m128*)&pair.pb);
        pair.dir.x = *(float*)(p1 + 0x130);
        pair.dir.y = *(float*)(p1 + 0x134);
        pair.dir.z = *(float*)(p1 + 0x138);
        Vector3::Normalized(&pair.pa, &pair.pb);
        angle = Vector3::SignedAngleBetween(&pair.dir, &pair.pa) + 180.0;
    }
    return g_pVirtualMachine->StackPushFloat(angle) ? 0 : -638;
}

// From src/Scripting/0x0065B7B0_ScriptCommand_GETORIENTATIONFROMLOCATION.cpp
// FUNCTION: 0x0065B7B0
int ScriptCommand::GETORIENTATIONFROMLOCATION(int, int)
{
    Vec4 v;
    v.x = 0.0f;
    v.y = 0.0f;
    v.z = 0.0f;
    EngineStructure* p = 0;
    if (g_pVirtualMachine->StackPopEngineStructure(1, (void **)&p) == 0)
        return -639;
    Vec4 t;
    t.x = p->x;
    t.y = p->y;
    t.z = p->z;
    *(__m128*)&v = *(__m128*)&t;
    if (g_pVirtualMachine->StackPushVector((float *)&v) == 0)
        return -638;
    if (p)
        delete p;
    return 0;
}

// From src/Scripting/0x00666B80_ScriptCommand_BUYDOWNLOAD.cpp
// FUNCTION: 0x00666B80
int ScriptCommand::BUYDOWNLOAD(int, int)
{
    ECBase::ECString s;
    unsigned value = 0;
    if (g_pVirtualMachine->StackPopString(&s) == 0)
        return -639;
    if (s.size() != 0) {
        if (EclipseGame::Get() != 0) {
            EclipseGame* g = EclipseGame::Get();
            OnlineFeatures* f = g->GetOnlineFeatures();
            void* target = f->field_6d24;
            if (target) {
                BuyDownloadMessage m;
                m.name = s;
                Messages::Send(&m, target);
                value = 1;
            }
        }
    }
    if (g_pVirtualMachine->StackPushInteger(value) == 0)
        return -638;
    return 0;
}

// From src/Scripting/0x0066D580_ScriptCommand_GETNUMTACTICS.cpp
// FUNCTION: 0x0066D580
int ScriptCommand::GETNUMTACTICS(int, int)
{
    int value = 0;
    int obj;
    if (g_pVirtualMachine->StackPopObject(&obj) == 0)
        return -639;
    PartyTactics* t = PartyTactics::Of(obj);
    if (t != 0 && t->s5c.GetByte_0xC() != 0) {
        int* p = (int*)t->s6c.GetAddress_0xC();
        int n = p[1] == 0 ? 0 : (p[2] - p[1]) >> 2;
        value = n;
    }
    return g_pVirtualMachine->StackPushInteger(value) ? 0 : -638;
}
