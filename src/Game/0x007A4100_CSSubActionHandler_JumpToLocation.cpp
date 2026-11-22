#include <xmmintrin.h>
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)
// Keep the save-only auxiliary arrays interface distinct from its read view.
#define CDataArrays SubActionDataArrays
#include "SubAction.h"  // verified class header (tools/adopt.py)
#undef CDataArrays
// The verified headers carry independent auxiliary vector and creature views.
#define std MovementPathStd
#define Vector3 MovementPathVector3
#include "MovementPath.h"  // verified class header (tools/adopt.py)
#undef Vector3
#undef std
#define Vector3 SyncAlignVector3
#define CCCreature SyncAlignCreatureLayout
#include "SyncAlign.h"  // verified class header (tools/adopt.py)
#undef CCCreature
#undef Vector3

__declspec(align(16)) struct Vector4 {
    float x, y, z, w;
};

struct Vec3 {
    float x, y, z;
};
struct __declspec(align(16)) JumpLocals { Vec3 out; int padding[4]; int flag; Vector4 a0, a1, d; };

namespace Vector3 { float LengthSquared2D(float *vec); }

class CCArea;
class CCCreature;

class CCObject {
public:
    virtual void v00(); virtual void v04(); virtual void v08(); virtual void v0C();
    virtual void v10(); virtual void v14(); virtual void v18(); virtual void v1C();
    virtual void v20(); virtual void v24(); virtual void v28(); virtual void v2C();
    virtual void v30(); virtual void v34(); virtual void v38(); virtual void v3C();
    virtual void v40(); virtual void v44(); virtual void v48(); virtual void v4C();
    virtual void v50(); virtual void v54(); virtual void v58(); virtual void v5C();
    virtual void v60(); virtual void v64(); virtual void v68(); virtual void v6C();
    virtual void v70(); virtual void v74(); virtual void v78(); virtual void v7C();
    virtual void v80(); virtual void v84(); virtual void v88(); virtual void v8C();
    virtual void v90(); virtual void v94(); virtual void v98(); virtual void v9C();
    virtual CCArea *GetArea();
    virtual void vA4(); virtual void vA8(); virtual void vAC();
    virtual void Play(int a, float b, float c, int d);
    virtual void vB4(); virtual void vB8(); virtual void vBC();
    virtual void vC0(); virtual void vC4(); virtual void vC8(); virtual void vCC();
    virtual void vD0(); virtual void vD4(); virtual void vD8(); virtual void vDC();
    virtual void vE0(); virtual void vE4(); virtual void vE8(); virtual void vEC();
    virtual void vF0(); virtual void vF4();
    virtual void SetLocation(CCArea *area, void *pos, int flag);
    void SetPosition(void *pos, bool force);
    void SetOrientation(void *v);
};

class CCCreature : public CCObject {
public:
    virtual void w00(); virtual void w01(); virtual void w02(); virtual void w03();
    virtual void w04(); virtual void w05(); virtual void w06(); virtual void w07();
    virtual void w08(); virtual void w09(); virtual void w0A(); virtual void w0B();
    virtual void w0C(); virtual void w0D(); virtual void w0E(); virtual void w0F();
    virtual void w10(); virtual void w11(); virtual void w12(); virtual void w13();
    virtual void w14(); virtual void w15(); virtual void w16(); virtual void w17();
    virtual void w18(); virtual void w19(); virtual void w1A(); virtual void w1B();
    virtual void w1C(); virtual void w1D(); virtual void w1E(); virtual void w1F();
    virtual void w20(); virtual void w21(); virtual void w22(); virtual void w23();
    virtual void w24(); virtual void w25(); virtual void w26(); virtual void w27();
    virtual void w28(); virtual void w29(); virtual void w2A(); virtual void w2B();
    virtual void w2C(); virtual void w2D(); virtual void w2E(); virtual void w2F();
    virtual void w30(); virtual void w31(); virtual void w32(); virtual void w33();
    virtual void w34();
    virtual int IsDead();
    bool InPartyByte();
    bool IsControlled();
    void ReattachAreasOfEffect(void *pos, int flag);
    MovementPath *Movement();
    bool PlaceInPartyFormation(CCCreature *controlled, void *arg);
};

class CClientExoApp {
public:
    char pad0[0xd0];
    CCObject *player;
    CCArea *GetAreaById(unsigned int id);
    CCCreature *GetControlledCreature();
};

extern CClientExoApp *g_clientExoApp;

class CCArea {
public:
    char pad0[4];
    SmartData::Attribute attribute;
    int GetSafeLocation(void *position, float maxRadius, void *path, int reachable, void *out,
                        bool snap, int creatureCheck, float minRadius);
};

// Read interface for the arrays; the save interface is carried by SubAction.h.
class CDataArrays {
public:
    Vector4 *GetVector(unsigned int index);
    int GetObject(unsigned int index);
    int GetFlag(unsigned int index);
};

class CSubActionOwner {
public:
    virtual void vf00(); virtual void vf04(); virtual void vf08(); virtual void vf0C();
    virtual CCCreature *GetCreature();
    SmartData::Attribute attribute;
};





class CSSubActionHandler {
public:
    int JumpToLocation(void *subAction, void *owner);
};

// FUNCTION: 0x007A4100
int CSSubActionHandler::JumpToLocation(void *subAction, void *owner)
{
    JumpLocals v;
    v.a0.x = 0; v.a0.y = 0; v.a0.z = 0;
    v.a1.x = 0; v.a1.y = 0; v.a1.z = 0;
    v.out.x = 0; v.out.y = 0; v.out.z = 0;
    CDataArrays *arrays = (CDataArrays *)((SubAction *)subAction)->data;
    CSubActionOwner *own = (CSubActionOwner *)owner;
    *(__m128 *)&v.a0 = *(__m128 *)arrays->GetVector(0);
    *(__m128 *)&v.a1 = *(__m128 *)arrays->GetVector(1);
    int obj = arrays->GetObject(0);
    v.flag = arrays->GetFlag(0);
    CCArea *area = g_clientExoApp->GetAreaById(obj);
    CCCreature *c = own->GetCreature();
    if (c != 0 && c->IsDead() != 1 && area != 0) {
    if (c->GetArea() == 0 && *((unsigned char *)c + 0x7d4) == 1) return 0;
    c->Play(1, 1.0f, -2.0f, 1);
    int mover = own->attribute.Get();
    c->Movement()->parameters->moverId = mover;
    if (c->InPartyByte() && !c->IsControlled()) {
        CCCreature *controlled = g_clientExoApp->GetControlledCreature();
        if (controlled != 0) {
            *(__m128 *)&v.d = _mm_sub_ps(*(__m128 *)&v.a0, *(__m128 *)((char *)controlled + 0x120));
            if (Vector3::LengthSquared2D((float *)&v.d) < 0.01f) {
                c->PlaceInPartyFormation(controlled, &v.a0);
            }
        }
    }
    int r = area->GetSafeLocation(&v.a0, 20.0f, c->Movement(), v.flag, &v.out, true, 1, 0.0f);
    if (r == 1) {
    ((EffectsHolder *)((char *)c + 0x70))->RemoveSyncEffects();
    SyncAlign *sync = (SyncAlign *)((char *)c + 0x744);
    sync->SetRate(0.0f);
    sync->StopPartnerRate();
    c->Movement()->Clear();
    CCObject *player = g_clientExoApp->player;
    CCArea *cur = (CCArea *)c->GetArea();
    if (area == cur) {
        c->SetPosition(&v.out, false);
        c->ReattachAreasOfEffect(&v.out, area->attribute.Get());
    } else {
        if (player != 0) {
            c->ReattachAreasOfEffect(&v.out, -1);
        }
        c->SetLocation(area, &v.out, 0);
        if (player == 0) c->ReattachAreasOfEffect(&v.out, area->attribute.Get());
    }
    c->SetOrientation(&v.a1);
    return 1;
    }
    c->Movement()->Clear();
    }
    return -1;
}
