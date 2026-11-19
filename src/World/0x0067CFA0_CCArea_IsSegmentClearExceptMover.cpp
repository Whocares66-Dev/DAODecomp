#include <windows.h>

namespace Math {
class CollisionOutputParameter {
public:
    virtual ~CollisionOutputParameter() {}
    int unk04;
    float unk08;
    float unk0C;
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
        unk08 = 0.0f;
        unk0C = 0.0f;
        unk3C = 0;
        unk10 = 0.0f;
        unk20 = 0;
        unk14 = 0.0f;
        unk24 = 0;
        unk18 = 0.0f;
        unk28 = -1;
        unk2C = 0;
        unk1C = 1.0f;
        unk04 = 0;
        unk34 = -1;
        unk38 = -1;
        unk30 = 0.0f;
    }
};
}

namespace Physics {
class PhysicsScene {
public:
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual bool vf10(void* out, void* from, void* to, int flags, int mask);
};
}

namespace Graphics {
class ISceneInstance {
public:
    void* GetPhysicsScene(int unused);
};
}

class CCArea {
public:
    int pad0[0x62C / 4];
    Graphics::ISceneInstance* scene;

    bool IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures);
};

class __declspec(align(16)) SegPoint {
public:
    float x;
    float y;
    float z;
    float w;
};

__forceinline void CopyPoint(SegPoint* d, void* s) {
    d->x = ((float*)s)[0];
    d->y = ((float*)s)[1];
    d->z = ((float*)s)[2];
}

// FUNCTION: 0x0067CFA0
bool CCArea::IsSegmentClearExceptMover(void* from, void* to, void* controller, bool excludeCreatures)
{
    static const double s_segmentHeightOffset = 0.5000009999999975;
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            SegPoint pts[2];
            SegPoint& a = pts[0];
            SegPoint& b = pts[1];
            a.x = ((float*)from)[0];
            a.y = ((float*)from)[1];
            a.z = ((float*)from)[2];
            b.x = ((float*)to)[0];
            b.y = ((float*)to)[1];
            b.z = ((float*)to)[2];
            a.z = (float)(a.z + s_segmentHeightOffset);
            b.z = (float)(b.z + s_segmentHeightOffset);
            unsigned int mask = 0x2011124;
            if (!excludeCreatures) {
                mask = 0x2011134;
            }
            Math::CollisionOutputParameter out;
            if (!ps->vf10(&out, &b, &a, mask, 0)) {
                return true;
            }
            if ((out.unk20 & 0x10) != 0 && out.unk28 == **(int**)((char*)controller + 0x10)) {
                return true;
            }
        }
    }
    return false;
}
