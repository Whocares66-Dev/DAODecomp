// Candidate for 0x006A3150 CCCreature::ApplyRootMotion. Check: python tools/daocheck.py <this file>

#include <xmmintrin.h>
#include <math.h>
#include <SEffectsHolder.h>

namespace Math {
class Vector4f {
public:
    float x, y, z, w;
    Vector4f* NormalizedW(const Vector4f* source);
};
}

class Vector3 {
public:
    float x, y, z;
    static Vector3* Normalized(Vector3* __restrict out, const Vector3* v);
    static float* FromAngle(float* out, float angle);
    static float ToAngle(const Vector3& v);
};

class Quaternion {
public:
    float x, y, z, w;
    static Quaternion* FromYawPitchRoll(Quaternion*, float yaw, float pitch, float roll);
    static float Yaw(Quaternion* q);
};

class Record {
public:
    int pad0[3];
    float rate;      // +0xC
};

class SyncAlign {
public:
    char pad0[0xC];
    Record* record;  // +0xC
    bool IsRateNegative();
    void SetRate(float rate);
    unsigned char StepToGoal(float dt, Math::Vector4f* pos, Quaternion* rot, Math::Vector4f* goalPos, Quaternion* goalRot,
                             float rateScale, Math::Vector4f* outPos, Quaternion* outRot);
    void AdjustRootMotion(float dt, Math::Vector4f* a, Quaternion* b, Math::Vector4f* c, Quaternion* d);
};

class RootMotion {
public:
    unsigned char Update(Math::Vector4f* pos, Math::Vector4f* orient, int ticks);
};

class AnimBase;

class AnimBase {
public:
    int pad0[0x20];
    RootMotion rootMotion;   // 0x80
};

class ModelObject {
public:
    virtual void vf00(void*); virtual void vf01(void*); virtual void vf02(void*); virtual void vf03(void*);
    virtual void vf04(void*); virtual void vf05(void*); virtual void vf06(void*); virtual void vf07(void*);
    virtual void vf08(void*); virtual void vf09(void*); virtual void vf0A(void*); virtual void vf0B(void*);
    virtual void vf0C(void*); virtual void vf0D(void*); virtual void vf0E(void*); virtual void vf0F(void*);
    virtual void vf10(void*); virtual void vf11(void*); virtual void vf12(void*); virtual void vf13(void*);
    virtual void vf14(void*); virtual void vf15(void*); virtual void vf16(void*); virtual void vf17(void*);
    virtual void vf18(void*); virtual void vf19(void*); virtual void vf1A(void*); virtual void vf1B(void*);
    virtual void vf1C(void*);
};

class CCObject {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03(); virtual void vf04();
    virtual void vf05(); virtual void vf06(); virtual void vf07(); virtual void vf08(); virtual void vf09();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13(); virtual void vf14();
    virtual void vf15(); virtual void vf16(); virtual void vf17(); virtual void vf18(); virtual void vf19();
    virtual void vf20(); virtual void vf21(); virtual void vf22(); virtual void vf23(); virtual void vf24();
    virtual void vf25(); virtual void vf26(); virtual void vf27(); virtual void vf28(); virtual void vf29();
    virtual void vf30(); virtual void vf31(); virtual void vf32(); virtual void vf33(); virtual void vf34();
    virtual void vf35(); virtual void vf36(); virtual void vf37(); virtual void vf38(); virtual void vf39();
    virtual void vf40(); virtual void vf41(); virtual void vf42(); virtual void vf43(); virtual void vf44();
    virtual void vf45(); virtual void vf46(); virtual void vf47(); virtual void vf48(); virtual void vf49();
    virtual void vf50(); virtual void vf51(); virtual void vf52(); virtual void vf53(); virtual void vf54();
    virtual void vf55(); virtual void vf56(); virtual void vf57(); virtual void vf58(); virtual void vf59();
    virtual void vf60(); virtual void vf61(); virtual void vf62(); virtual void vf63(); virtual void vf64();
    virtual void vf65(); virtual void vf66(); virtual void vf67(); virtual void vf68(); virtual void vf69();
    virtual void ApplyRootMotion(float dt);                   // slot 70
    virtual void MoveTo(float dt, void* pos, void* rot);      // slot 71
    int pad0[(0x120 - 4) / 4];
    float unk120, unk124, unk128;
    int pad2;
    float unk130, unk134, unk138;
    int pad3[(0x1C0 - 0x13C) / 4];
    float unk1C0;
    int pad4[(0x420 - 0x1C4) / 4];
    unsigned char unk420;
    char pad5[0x744 - 0x421];
    SyncAlign syncAlign;                                      // +0x744
    ModelObject* GetModelObject();
    void RefreshGroundCache();
    void SetPosition(void* position, bool force);
    void SetOrientation(const __m128* v);
};

class CCCreature : public CCObject {
public:
    virtual void ApplyRootMotion(float dt);
};

// FUNCTION: 0x006A3150
void CCCreature::ApplyRootMotion(float dt)
{
    AnimBase* anim = (AnimBase*)((SEffectsHolder*)((char*)this + 0x70))->GetAnimation();
    if (anim == 0 || GetModelObject() == 0) {
        return;
    }
    struct { Quaternion rotation; __declspec(align(16)) Math::Vector4f position; __declspec(align(16)) Math::Vector4f scratch; } model;
    Math::Vector4f& modelA=model.position;
    Quaternion& modelB=model.rotation;
    Math::Vector4f& angles=model.scratch;
    ModelObject* mo = (ModelObject*)GetModelObject();
    mo->vf0D(&modelA);
    mo = (ModelObject*)GetModelObject();
    mo->vf0E(&modelB);
    RootMotion* rm = &anim->rootMotion;
    struct { Quaternion rotation; volatile float absRate; Math::Vector4f adjusted; Math::Vector4f source; } motion;
    Math::Vector4f& rot=motion.adjusted;
    rot.x=0.0f; rot.y=0.0f; rot.z=0.0f; rot.w=1.0f;
    Quaternion& qStack58=motion.rotation;
    qStack58.w=1.0f; qStack58.x=0.0f; qStack58.y=0.0f; qStack58.z=0.0f;
    Math::Vector4f& pos=motion.source;
    pos.x=unk120; pos.y=unk124; pos.z=unk128;
    __declspec(align(16)) Math::Vector4f outRot;
    outRot.x=pos.x; outRot.y=pos.y; outRot.z=pos.z;
    __declspec(align(16)) Math::Vector4f vel;
    vel.x=unk130; vel.y=unk134; vel.z=unk138;
    __declspec(align(16)) Math::Vector4f velCopy;
    velCopy.x=pos.x; velCopy.y=pos.y; velCopy.z=pos.z;
    __declspec(align(16)) Math::Vector4f orient;
    orient.x=unk130; orient.y=unk134; orient.z=unk138;
    unsigned char moved=rm->Update(&velCopy,&orient,(int)(dt*1000.0));
    if (moved) *(__m128*)&pos=*(__m128*)rm;
    SyncAlign* sa=&syncAlign;
    Record* rec=sa->record;
    bool bVar3;
    if(rec==0 || !((motion.absRate=(float)fabs((double)rec->rate))>1e-06f)) {
        bVar3=false;
        if(!moved) return;
    } else bVar3=true;
    rec=(Record* volatile&)sa->record;
    unsigned char uVar6=0;
    __declspec(align(16)) Math::Vector4f stepPos;
    if(rec==0 || !(rec->rate>1e-06f)) {
        if(sa->IsRateNegative()) {
            Quaternion goalRot;
            goalRot.x=0.0f; goalRot.y=0.0f; goalRot.z=0.0f; goalRot.w=1.0f;
            Math::Vector4f goalPos;
            goalPos.w=1.0f; goalPos.x=0.0f; goalPos.y=0.0f; goalPos.z=0.0f;
            stepPos.x=velCopy.x; stepPos.y=velCopy.y; stepPos.z=velCopy.z; stepPos.w=1.0f;
            sa->StepToGoal(dt,&modelA,&modelB,&stepPos,
                Quaternion::FromYawPitchRoll((Quaternion*)&angles,Vector3::ToAngle(*(Vector3*)&orient),0.0f,0.0f),-1.0f,&goalPos,&goalRot);
            float* fp=Vector3::FromAngle(&angles.x,Quaternion::Yaw(&goalRot));
            *(__m128*)&vel=*(__m128*)fp;
            outRot.NormalizedW(&goalPos);
        } else {
            *(__m128*)&outRot=*(__m128*)&velCopy;
            *(__m128*)&vel=*(__m128*)&orient;
        }
    } else {
        sa->AdjustRootMotion(dt,&modelA,&modelB,&rot,&qStack58);
        float* fp=Vector3::FromAngle(&stepPos.x,Quaternion::Yaw(&qStack58));
        *(__m128*)&vel=*(__m128*)fp;
        outRot.NormalizedW(&rot);
    }
    RefreshGroundCache();
    outRot.z=unk1C0;
    if(unk420==0) MoveTo(dt,&outRot,&pos);
    else SetPosition(&outRot,false);
    vel.z=0.0f;
    Vector3* nv=Vector3::Normalized((Vector3*)&angles,(const Vector3*)&vel);
    *(__m128*)&vel=*(__m128*)nv;
    SetOrientation((const __m128*)&vel);
    rec=sa->record;
    if(rec!=0 && rec->rate < -1e-06f) {
        RefreshGroundCache();
        velCopy.z=unk1C0;
        stepPos.x=velCopy.x; stepPos.y=velCopy.y; stepPos.z=velCopy.z; stepPos.w=1.0f;
        uVar6=sa->StepToGoal(dt,&modelA,&modelB,&stepPos,
            Quaternion::FromYawPitchRoll((Quaternion*)&angles,Vector3::ToAngle(*(Vector3*)&orient),0.0f,0.0f),-1.0f,&rot,&qStack58);
    }
    if(bVar3) {
        mo=(ModelObject*)GetModelObject(); mo->vf04(&rot);
        mo=(ModelObject*)GetModelObject(); mo->vf07(&qStack58);
        if(uVar6) { sa->SetRate(0.0f); return; }
    }
}
