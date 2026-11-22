// Candidate for 0x00648DA0 World::IsRayClear.

#include "Math/CollisionOutputParameter.h"  // verified class header (tools/adopt.py)
inline Math::CollisionOutputParameter::~CollisionOutputParameter() {}

inline Math::CollisionOutputParameter::CollisionOutputParameter(void*) {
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
    Math::CollisionOutputParameter out(0);
    char hit = scene->CollideRay(&out, from, to, *(unsigned int*)&arg3, 0);
    return hit == 0;
}
