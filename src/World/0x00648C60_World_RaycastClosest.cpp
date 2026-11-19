// Candidate for 0x00648C60 World::RaycastClosest.
#include <xmmintrin.h>

namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    int unk4;
    float unk8;
    float unkC;
    float unk10;
    float unk14;
    float unk18;
    float unk1C;
    int unk20;
    int unk24;
    int unk28;
    int unk2C;
    float unk30;
    int unk34;
    int unk38;
    int unk3C;
    CollisionOutputParameter() {
        unk8 = 0.0f;
        unkC = 0.0f;
        unk3C = 0;
        unk10 = 0.0f;
        unk20 = 0;
        unk14 = 0.0f;
        unk24 = 0;
        unk18 = 0.0f;
        unk28 = -1;
        unk2C = 0;
        unk1C = 1.0f;
        unk4 = 0;
        unk34 = -1;
        unk38 = -1;
        unk30 = 0.0f;
    }
};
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
        Math::CollisionOutputParameter out;
        HitPoint16 hit;
        Vector3 tmp;
        char hitOk = scene->CollideRay(&out, p0, p1, mask, 0);
        if (hitOk != 0) {
            tmp.x = out.unk8;
            tmp.y = out.unkC;
            tmp.z = out.unk10;
            hit.p.CopyXYZ(&tmp);
            *(__m128*)record = *(__m128*)&hit;
            ClassifyHit(record, &out);
            record->unk18 = (char)(~((unsigned int)out.unk20 >> 0x18) & 1);
            record->unk20[0] = out.unk24;
            record->unk20[1] = out.unk20;
            record->unk20[2] = out.unk38;
            return true;
        }
    }
    return false;
}
