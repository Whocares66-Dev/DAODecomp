// Candidate for 0x00648C60 World::RaycastClosest.
#include <xmmintrin.h>
#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)

namespace Math {
inline CollisionOutputParameter::~CollisionOutputParameter() {}
inline CollisionOutputParameter::CollisionOutputParameter(void*) {
    f8 = 0.0f;
    fC = 0.0f;
    i3C = 0;
    f10 = 0.0f;
    i20 = 0;
    f14 = 0.0f;
    i24 = 0;
    f18 = 0.0f;
    i28 = -1;
    i2C = 0;
    f1C = 1.0f;
    const_cast<int&>(unk4) = 0;
    i34 = -1;
    i38 = -1;
    f30 = 0.0f;
}
}

class Scene {
public:
    virtual void vf0();
    virtual void vf4();
    virtual void vf8();
    virtual void vfC();
    virtual char CollideRay(Math::CollisionOutputParameter* out, void* from, void* to, unsigned int radiusBits, int zero);
};

class Vector3 {
public:
    float x;
    float y;
    float z;
    void* CopyXYZ(void* src);
};

class __declspec(align(16)) HitPoint16 {
public:
    Vector3 p;
    float w;
};

class World {
public:
    class __declspec(align(16)) HitResult {
    public:
        float unk0;
        float unk4;
        float unk8;
        int unkC;
        int unk10;
        int unk14;
        char unk18;
        int unk1C;
        int unk20[4];
        HitResult();
    };
    static Scene* CurrentScene();
    void ClassifyHit(HitResult* record, Math::CollisionOutputParameter* out);
    bool RaycastClosest(HitResult* record, float* p0, float* p1, unsigned int mask);
};


// FUNCTION: 0x00648C60
bool World::RaycastClosest(HitResult* record, float* p0, float* p1, unsigned int mask)
{
    Scene* scene = CurrentScene();
    if (scene != 0) {
        Math::CollisionOutputParameter out(0);
        HitPoint16 hit;
        Vector3 tmp;
        char hitOk = scene->CollideRay(&out, p0, p1, mask, 0);
        if (hitOk != 0) {
            tmp.x = out.f8;
            tmp.y = out.fC;
            tmp.z = out.f10;
            hit.p.CopyXYZ(&tmp);
            *(__m128*)record = *(__m128*)&hit;
            ClassifyHit(record, &out);
            record->unk18 = (char)(~((unsigned int)out.i20 >> 0x18) & 1);
            record->unk20[0] = out.i24;
            record->unk20[1] = out.i20;
            record->unk20[2] = out.i38;
            return true;
        }
    }
    return false;
}
