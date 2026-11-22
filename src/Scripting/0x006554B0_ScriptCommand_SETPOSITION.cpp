#include "EffectsHolder.h"

// The animation headers describe different subsets of the same engine types.
// Keep their auxiliary declarations local to the interface that uses them.
#define Vector3 RootMotionVector3
#include "RootMotion.h"
#undef Vector3

#define Vector3 SyncVector3
#define Vector4f SyncVector4f
#define Quaternion SyncQuaternion
#define RootMotion SyncRootMotion
#define CCCreature SyncCreature
#include "SyncAlign.h"
#undef CCCreature
#undef RootMotion
#undef Quaternion
#undef Vector4f
#undef Vector3

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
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

class MovementPath;
class CCArea;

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
            AnimNode* anim = ((CCAnimBase*)eh)->GetAnimation();
            ((RootMotion*)anim->GetRootMotion())->Reset();
            c->SetPosition(&out, false);
            return 0;
        }
    }
    return 0;
}


