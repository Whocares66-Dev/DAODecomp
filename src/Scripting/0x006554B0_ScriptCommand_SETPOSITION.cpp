#include <windows.h>
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

struct Vec3 {
    float x, y, z;
};

class CVirtualMachine {
public:
    int StackPopObject(int* id);
    int StackPopVector(float* v);
    int StackPopInteger(int* value);
};

class CClientExoApp {
public:
    unsigned int GetGameObjectById(int id);
    void* GetControlledCreature();
};

extern CVirtualMachine* g_pVirtualMachine;
extern CClientExoApp* g_clientExoApp;

class RootMotion {
public:
    void Reset();
};

class SyncAlign {
public:
    void SetRate(float rate);
    void StopPartnerRate();
};

class MovementPath;
class CCArea;

class EffectsHolder {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void* GetAnimation();
    void RemoveSyncEffects();
};

class CCObject {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject* ReturnZero_10();
    virtual void vf14();
    virtual CCObject* ReturnThis();
    CCArea* Area();
    void SetPosition(void* position, bool force);
    char pad4[0x10];
    char type;
};

class CCCreature : public CCObject {
public:
    bool InPartyByte();
    bool IsControlled();
    MovementPath* Movement();
    bool PlaceInPartyFormation(CCCreature* controlled, float* arg);
};

class CCArea {
public:
    int GetSafeLocation(void* position, float maxRadius, void* path, int reachable, void* out, bool snap, int creatureCheck, float minRadius);
};

class Vector3 {
public:
    static float LengthSquared2D(float* vec);
};

class ScriptCommand {
public:
    int SETPOSITION(int, int);
    int unk0;
    int mode;
};

// FUNCTION: 0x006554B0
int ScriptCommand::SETPOSITION(int, int)
{
    Vec4 pos;
    float objF;
    pos.x = 0.0f;
    pos.y = 0.0f;
    pos.z = 0.0f;
    int flag;
    Vec4 out;
    if (g_pVirtualMachine->StackPopObject((int*)&objF) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopVector(&pos.x) == 0)
        return -639;
    if (g_pVirtualMachine->StackPopInteger(&flag) == 0)
        return -639;
    CCObject* obj = (CCObject*)g_clientExoApp->GetGameObjectById(*(int*)&objF);
    if (obj == 0)
        return 0;
    if (obj->ReturnThis() == 0)
        return 0;
    CCObject* o = obj->ReturnThis();
    if (o == 0)
        return 0;
    if (o->ReturnThis() == 0)
        return 0;
    if (flag == 0 || o->type != 6) {
        o->SetPosition(&pos, false);
        return 0;
    }
    CCCreature* c = (CCCreature*)o->ReturnZero_10();
    CCArea* area = o->Area();
    if (area != 0 && c != 0) {
        if (c->InPartyByte()) {
            if (!c->IsControlled()) {
                CCCreature* controlled = (CCCreature*)g_clientExoApp->GetControlledCreature();
                if (controlled != 0) {
                    Vec4 diff;
                    _mm_store_ps((float*)&diff, _mm_sub_ps(_mm_load_ps((float*)&pos), _mm_load_ps((float*)((char*)controlled + 0x120))));
                    if (Vector3::LengthSquared2D((float*)&diff) < 0.01f)
                        c->PlaceInPartyFormation(controlled, &pos.x);
                }
            }
        }
        out.x = 0.0f;
        out.y = 0.0f;
        out.z = 0.0f;
        int r = area->GetSafeLocation(&pos, 5.0f, c->Movement(), 1, &out, true, 1, 0.0f);
        if (r == 1) {
            EffectsHolder* eh = (EffectsHolder*)((char*)c + 0x70);
            eh->RemoveSyncEffects();
            SyncAlign* sa = (SyncAlign*)((char*)c + 0x744);
            sa->SetRate(0.0f);
            sa->StopPartnerRate();
            void* anim = eh->GetAnimation();
            ((RootMotion*)((char*)anim + 0x80))->Reset();
            c->SetPosition(&out, false);
            return 0;
        }
    }
    return 0;
}


