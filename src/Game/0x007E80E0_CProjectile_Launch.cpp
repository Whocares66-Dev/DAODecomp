#include <xmmintrin.h>
#include "CRules.h"
// Supply the legacy member declaration missing from the verified interface;
// no data members or existing signatures are changed.
#define NormalizedOrXAxis(...) NormalizedOrXAxis(__VA_ARGS__); void* FromHomogeneous(void* v)
#include "Quaternion.h"
#undef NormalizedOrXAxis
// Candidate for 0x007E80E0 CProjectile::Launch.
struct __declspec(align(16)) AlignedVec4 { float x,y,z,w; AlignedVec4() {} AlignedVec4(float a,float b,float c) : x(a),y(b),z(c) {} };

namespace std {
struct wstring {
    char pad0[20];
    int size;
    int pad1;
    wstring();
    ~wstring();
};
}

class SoundEventInstance {
public:
    int pad[50];
    SoundEventInstance();
    bool Stop(unsigned char immediate);
    void Set3DPosition(void* position);
    bool Resolve(void* name, bool loadProject, bool precache, int mode);
    bool Start(int startArg, bool cutsceneScale);
};

extern CRules* g_rules;

struct CClientExoApp {
    int GetObjectById(unsigned int id);
};
extern CClientExoApp* g_clientExoApp;

void* operator new(unsigned int size);

namespace GraphicsStructures {
struct Object {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(); virtual void vf24(); virtual void vf28(); virtual void vf2C();
    virtual void vf30(); virtual void vf34(void* out); virtual void vf38(void* out);
    virtual void vf3C(); virtual void vf40(); virtual void vf44(); virtual void vf48();
    virtual void vf4C(); virtual void vf50(); virtual void vf54(); virtual void vf58();
    virtual void vf5C(); virtual void vf60(); virtual void vf64(); virtual void vf68();
    virtual void vf6C(); virtual void vf70(); virtual void vf74(); virtual void vf78();
    virtual void vf7C(); virtual void vf80(); virtual void vf84(); virtual void vf88();
    virtual void vf8C(); virtual void vf90(); virtual void vf94(); virtual void vf98();
    virtual void vf9C(int a); virtual void vfA0(); virtual void vfA4(); virtual void vfA8();
    virtual void vfAC(); virtual void vfB0(); virtual void vfB4(); virtual void vfB8();
    virtual void vfBC(); virtual void vfC0(); virtual void vfC4(); virtual void vfC8();
    virtual void vfCC(); virtual void vfD0(); virtual void vfD4(); virtual void vfD8();
    virtual void vfDC(); virtual void vfE0(); virtual void vfE4(); virtual void vfE8();
    virtual void vfEC(); virtual void vfF0(); virtual void vfF4(); virtual void vfF8(int a);
};
}

struct AnimModelLods {
    int pad0;
    GraphicsStructures::Object* part;
};

struct AnimBase {
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual void vf10(); virtual void vf14(); virtual void vf18(); virtual void vf1C();
    virtual void vf20(float f, int b);
    char pad0[0x18 - 4];
    AnimModelLods* inner;
    bool SetPosition(void* position3);
};

struct CCObject {
    virtual ~CCObject();
    virtual void SetId(unsigned int id);
    virtual void vf08(); virtual void vf0C(); virtual void vf10(); virtual void vf14();
    virtual void vf18(); virtual void vf1C(); virtual void vf20(); virtual void vf24();
    virtual void vf28(); virtual void vf2C(); virtual void vf30(); virtual void vf34();
    virtual void vf38(); virtual void vf3C(); virtual void vf40(); virtual void vf44();
    virtual void vf48(); virtual void vf4C(); virtual void vf50(); virtual void vf54();
    virtual void vf58(); virtual void vf5C(); virtual void vf60(); virtual void vf64();
    virtual void vf68(); virtual void vf6C(); virtual void vf70(); virtual void vf74();
    virtual void vf78(); virtual void vf7C(); virtual void vf80(); virtual void vf84();
    virtual void vf88(); virtual void vf8C(); virtual void vf90(); virtual void vf94();
    virtual void vf98(); virtual void vf9C(); virtual void vfA0(); virtual void vfA4();
    virtual void vfA8(); virtual void vfAC();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    void SetPosition(void* position, bool force);
};

class CProjectile : public CCObject {
public:
    char pad0[0x120 - 0x4];
    Vec4 position;
    char pad1[0x154 - 0x130];
    AnimBase* animBase;
    char pad2[0x440 - 0x158];
    bool launched;
    char pad3[0x450 - 0x441];
    Vec4 velocity;
    float mass;
    float initialSpeed;
    char pad4[0x484 - 0x468];
    SoundEventInstance* flyingSound;
    char pad5[0x4a4 - 0x488];
    int projectileRow;
    char pad6[0x4bc - 0x4a8];
    unsigned int casterId;

    int GetCasterHoldNode();
    void* GetAttackRecord();
    int ScatterMissAim();
    bool SetModelRotation(void* rotation);
    void* GetModelRotation(void* out);
    void* GetSourcePosition(void* out);
    void* GetLaunchRotation(void* out);
    void SetWeaponTrailsActive(bool active);
    void Launch();
};

// FUNCTION: 0x007E80E0
void CProjectile::Launch()
{
    float speed;
    AlignedVec4 pos;
    Quaternion buf74;
    union { float position[3]; float rotation[4]; } spawn;
    struct { Quaternion rotation; Vec4 direction; } axis;

    g_rules->GetFloat(4, projectileRow, 0x90fc93bb, &mass);
    g_rules->GetFloat(4, projectileRow, 0x883650aa, &initialSpeed);
    if (g_clientExoApp->GetObjectById(casterId) != 0) {
        int holdNode = GetCasterHoldNode();
        GraphicsStructures::Object* part = animBase->inner->part;
        if (part != 0) {
            part->vf34(&pos);
            part->vf38(&buf74);
            part->vfF8(holdNode);
            SetPosition(((Vector3*)&spawn.position)->FromHomogeneous(&pos), false);
            SetModelRotation(&buf74);
            goto afterSpawn;
        }
    }
    SetPosition(GetSourcePosition(&spawn.position), false);
    SetModelRotation(GetLaunchRotation(&spawn.rotation));
    animBase->SetPosition(&position);
afterSpawn:
    if (*(int*)GetAttackRecord() == 3) {
        ScatterMissAim();
    }
    animBase->vf20(1.0f, 0);
    {
        GraphicsStructures::Object* part = animBase->inner->part;
        if (part != 0) {
            part->vf9C(1);
        }
    }
    SetWeaponTrailsActive(true);
    Play(0x1f5, 1.0f, -1.0f, 1);
    speed = initialSpeed;
    float* d = &((Quaternion*)GetModelRotation(&axis.rotation))->GetYAxis((Vector3*)&axis.direction)->x;
    pos.AlignedVec4::AlignedVec4(speed * d[0], d[1] * speed, speed * d[2]);
    _mm_store_ps(&velocity.x, _mm_load_ps(&pos.x));
    std::wstring sound;
    bool ok = g_rules->GetString(4, projectileRow, 0xe9d96d07, &sound);
    if (ok && sound.size != 0) {
        if (flyingSound == 0) {
            flyingSound = new SoundEventInstance();
        }
        flyingSound->Stop(0);
        flyingSound->Set3DPosition(&position);
        flyingSound->Resolve(&sound, false, false, 0);
        flyingSound->Start(0, false);
    }
    launched = true;
}
