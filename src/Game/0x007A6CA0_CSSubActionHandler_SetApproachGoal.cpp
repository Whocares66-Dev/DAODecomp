#include <xmmintrin.h>

class CCCreature;

struct Vector3 {
    float x, y, z;
};

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

class CDataArrays {
public:
    Vector3 *GetVector(unsigned int index);
    float GetFloat(unsigned int index);
    void SetVector(unsigned int index, Math::Vector4f *value);
    void SetFlag(int index, int value);
};

class CSSubActionHandler {
public:
    void *PlainApproachGoal(void *out, void *area, void *creature, void *place, float distance, float minimum);
    bool ChooseAwayGoal(void *area, void *creature, Math::Vector4f *place, float distance, void *out);
    bool SetApproachGoal(CCCreature *creature, CDataArrays *arrays, void *param3);
};

// FUNCTION: 0x007A6CA0
bool CSSubActionHandler::SetApproachGoal(CCCreature *creature, CDataArrays *arrays, void *param3)
{
    float fVar4;
    float minimum;
    float distance;
    Math::Vector4f local_40;
    Math::Vector4f local_30;
    Math::Vector4f local_20;
    bool cVar1;

    Vector3 *pv = arrays->GetVector(1);
    local_30.x = pv->x;
    local_30.y = pv->y;
    local_30.z = pv->z;
    minimum = arrays->GetFloat(0);
    distance = arrays->GetFloat(1);
    fVar4 = arrays->GetFloat(4);
    cVar1 = true;
    local_40.x = 0.0f;
    local_40.y = 0.0f;
    local_40.z = 0.0f;
    if (fVar4 == 0.0f) {
        void *p = PlainApproachGoal(&local_20, param3, creature, &local_30, distance, minimum);
        *(__m128 *)&local_40 = *(__m128 *)p;
    } else {
        cVar1 = ChooseAwayGoal(param3, creature, &local_30, fVar4, &local_40);
    }
    if (cVar1) {
        arrays->SetVector(1, &local_40);
        arrays->SetFlag(3, 1);
    }
    return cVar1;
}
