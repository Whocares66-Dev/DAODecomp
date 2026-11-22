// Candidate for 0x007A51F0 CSSubActionHandler::TurnToward.

#include <math.h>
#include <xmmintrin.h>
#include "EffectsHolder.h"  // verified class header (tools/adopt.py)

struct __declspec(align(16)) Vector3 {
    union { struct { float x, y, z, w; }; __m128 simd; };
    static Vector3* Normalized(Vector3*, const Vector3*);
    static float ToAngle(const Vector3&);
};

namespace Angle {
    float Wrap(float angle, float lo, float hi);
}

class CDataArrays {
public:
    int GetFlag(unsigned int index);
    void SetFlag(unsigned int index, int value);
};

class CCObject;
struct MoveUpdate { Vector3 position, orientation, velocity; int delta, area; CCObject *target; };
class MovementController {
public:
    char pad0[0x74];
    unsigned char flag74;
    char pad1[0xd0 - 0x75];
    unsigned int targetId;
    void SetDesiredFacing(float *dir);
    void SetMoveTarget(int targetId, unsigned char flag);
    void ClearMoveTarget();
    void RequestStop();
    void Update(MoveUpdate *snap);
};

class CClientExoApp {
public:
    CCObject *GetObjectById(unsigned int id);
};

extern CClientExoApp *g_clientExoApp;

class CCObject {
public:
    virtual ~CCObject();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual CCObject *vf10();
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
    virtual void vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78(float v);
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual int vfA0();
    void SetOrientation(const Vector3*);
    char pad0[0x60];
    EffectsHolder effects;
    char pad1[0x120 - 0x71 + 1 - sizeof(EffectsHolder)];
    Vector3 position;
    Vector3 orientation;
    char pad2[0x2b8 - 0x140];
    struct Timer { int pad[2]; int deltaMilliseconds; } *timer;
    char pad3[0xa30 - 0x2bc];
    MovementController movement;
};

class CSSubActionHandler {
public:
    static int __stdcall TurnToward(CCObject *owner, CDataArrays *arrays, float *dir, int target, unsigned char flag);
};

// FUNCTION: 0x007A51F0
int __stdcall CSSubActionHandler::TurnToward(CCObject *owner, CDataArrays *arrays, float *dir, int target, unsigned char flag)
{
    static float s_doneAngleDegrees = 1.0f;
    float lenSq = dir[1] * dir[1] + dir[0] * dir[0] + dir[2] * dir[2];
    if (!(lenSq < 1e-06f)) {
        Vector3 in;
        in.x = dir[0];
        in.y = dir[1];
        in.z = 0.0f;
        
        { Vector3 tmp; in.simd = Vector3::Normalized(&tmp, &in)->simd; }
        double ang = Vector3::ToAngle(in);
        float w = Angle::Wrap((float)(ang - Vector3::ToAngle(owner->orientation)), -180.0f, 180.0f);
        float deg = fabsf(w);
        if (arrays->GetFlag(0) == 0) {
            if (deg <= s_doneAngleDegrees) {
                return 1;
            }
            arrays->SetFlag(0, 1);
        }
        if (deg > s_doneAngleDegrees && (owner->effects.GetEffectsFlags() & 2) != 0) {
            return -8;
        }
        CCObject *ctl = owner->vf10();
        if (ctl != 0) {
            CCObject *obj = owner->vf10();
            MovementController *mc = &obj->movement;
            mc->SetDesiredFacing(dir);
            mc->SetMoveTarget(target, flag);
            if (mc->flag74 == 0) {
                MoveUpdate snap;
                snap.position.x = 0.0f; snap.position.y = 0.0f; snap.position.z = 0.0f;
                snap.orientation.x = 0.0f; snap.orientation.y = 0.0f; snap.orientation.z = 0.0f;
                snap.velocity.x = 0.0f; snap.velocity.y = 0.0f; snap.velocity.z = 0.0f;
                snap.area = 0;
                snap.target = 0;
                snap.delta = obj->timer->deltaMilliseconds;
                snap.area = obj->vfA0();
                snap.position.simd = obj->position.simd;
                snap.orientation.simd = obj->orientation.simd;
                CClientExoApp *app = g_clientExoApp;
                unsigned id = mc->targetId;
                snap.target = app->GetObjectById(id);
                mc->Update(&snap);
                obj->SetOrientation(&snap.orientation);
            }
            if (deg <= s_doneAngleDegrees) {
                mc->ClearMoveTarget();
                mc->RequestStop();
                return 1;
            }
        } else {
            owner->vf78(Vector3::ToAngle(in));
            if (deg <= s_doneAngleDegrees) return 1;
        }
    } else return 1;
    return 0;
}
