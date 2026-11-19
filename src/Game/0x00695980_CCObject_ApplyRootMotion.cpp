// Candidate for 0x00695980 CCObject::ApplyRootMotion.
#include <xmmintrin.h>

struct __declspec(align(16)) Vec4f {
    float x, y, z, w;
};

class Vector3 {
public:
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
};

class AnimBase;

class RootMotion {
public:
    unsigned char Update(void* pos, void* orient, int ticks);
};

class AnimBase {
public:
    int pad0[0x20];
    RootMotion rootMotion;
};

class EffectsSub {
public:
    virtual void vs00(); virtual void vs01(); virtual void vs02(); virtual void vs03(); virtual void vs04();
    virtual void vs05(); virtual void vs06(); virtual void vs07(); virtual void vs08(); virtual void vs09();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23();
    virtual AnimBase* GetAnimation();
};

class CCObject {
public:
    virtual void vs00(); virtual void vs01(); virtual void vs02(); virtual void vs03(); virtual void vs04();
    virtual void vs05(); virtual void vs06(); virtual void vs07(); virtual void vs08(); virtual void vs09();
    virtual void vs10(); virtual void vs11(); virtual void vs12(); virtual void vs13(); virtual void vs14();
    virtual void vs15(); virtual void vs16(); virtual void vs17(); virtual void vs18(); virtual void vs19();
    virtual void vs20(); virtual void vs21(); virtual void vs22(); virtual void vs23(); virtual void vs24();
    virtual void vs25(); virtual void vs26(); virtual void vs27(); virtual void vs28(); virtual void vs29();
    virtual void vs30(); virtual void vs31(); virtual void vs32(); virtual void vs33(); virtual void vs34();
    virtual void vs35(); virtual void vs36(); virtual void vs37(); virtual void vs38(); virtual void vs39();
    virtual void vs40(); virtual void vs41(); virtual void vs42(); virtual void vs43(); virtual void vs44();
    virtual void vs45(); virtual void vs46(); virtual void vs47(); virtual void vs48(); virtual void vs49();
    virtual void vs50(); virtual void vs51(); virtual void vs52(); virtual void vs53(); virtual void vs54();
    virtual void vs55(); virtual void vs56(); virtual void vs57(); virtual void vs58(); virtual void vs59();
    virtual void vs60(); virtual void vs61(); virtual void vs62(); virtual void vs63(); virtual void vs64();
    virtual void vs65(); virtual void vs66(); virtual void vs67(); virtual void vs68(); virtual void vs69();
    virtual void ApplyRootMotion(float dt);
    virtual void MoveTo(float dt, void* pos, void* rm);
    int pad0[0x18];
    EffectsSub fx;
    int pad1[0x2b];
    Vec4f position;
    Vec4f orientation;
    int pad2[0xb8];
    unsigned char manualPlacement;
    void SetPosition(void* position, bool force);
    void SetOrientation(const __m128* v);
};

// FUNCTION: 0x00695980
void CCObject::ApplyRootMotion(float dt)
{
    AnimBase* anim = fx.GetAnimation();
    if (anim == 0) {
        return;
    }
    RootMotion* rm = &anim->rootMotion;
    Vec4f pos;
    __m128 p = *(__m128*)&position;
    Vec4f orient;
    orient.x = orientation.x;
    orient.y = orientation.y;
    *(__m128*)&pos = p;
    orient.z = orientation.z;
    if (!rm->Update(&pos, &orient, (int)(dt * 1000.0))) {
        return;
    }
    if (manualPlacement == 0) {
        MoveTo(dt, &pos, rm);
    } else {
        SetPosition(&pos, false);
    }
    orient.z = 0.0f;
    Vec4f out;
    Vec4f* r = (Vec4f*)Vector3::Normalized((Vector3*)&out, (const Vector3*)&orient);
    *(__m128*)&orient = *(__m128*)r;
    SetOrientation((const __m128*)&orient);
}
