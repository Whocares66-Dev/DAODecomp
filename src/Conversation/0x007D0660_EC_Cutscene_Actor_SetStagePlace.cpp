#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x, y, z, w;
};

class Quaternion {
public:
    static Vec4* RotateVector(Vec4* out, const Vec4* q, const Vec4* v);
};

class CutscenePlayer {
public:
    int pad0[0xa0 / 4];
    Vec4 stagePosition;
    Vec4 stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetModelPlace(Vec4* position, unsigned char storeBase);
    void SetStagePlace(const Vec4* localPosition, int flag);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Vec4* localPosition, int flag)
{
    CutscenePlayer* p = player;
    Vec4 tmp;
    Vec4* r = Quaternion::RotateVector(&tmp, &p->stageOrientation, localPosition);
    Vec4 out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}
