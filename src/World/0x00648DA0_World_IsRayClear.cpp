// Candidate for 0x00648DA0 World::IsRayClear.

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

class World {
public:
    static Scene* CurrentScene();
    bool IsRayClear(void* from, void* to, float arg3, unsigned int mask);
};

// FUNCTION: 0x00648DA0
bool World::IsRayClear(void* from, void* to, float arg3, unsigned int mask)
{
    Scene* scene = CurrentScene();
    if (scene == 0) {
        return false;
    }
    Math::CollisionOutputParameter out;
    char hit = scene->CollideRay(&out, from, to, *(unsigned int*)&arg3, 0);
    return hit == 0;
}
