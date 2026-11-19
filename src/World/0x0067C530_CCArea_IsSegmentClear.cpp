#include <windows.h>

namespace Math {
class CollisionOutputParameter {
public:
    CollisionOutputParameter()
    {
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

    bool IsSegmentClear(void* from, void* to);
};

// FUNCTION: 0x0067C530
bool CCArea::IsSegmentClear(void* from, void* to)
{
    if (scene != 0) {
        Physics::PhysicsScene* ps = (Physics::PhysicsScene*)scene->GetPhysicsScene(0);
        if (ps != 0) {
            Math::CollisionOutputParameter out;
            if (!ps->vf10(&out, from, to, 0x24, 0)) {
                return true;
            }
        }
    }
    return false;
}
