#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

class CutscenePlayer {
public:
    int pad0[0xa0 / 4];
    Vec4 stagePosition;
    Quaternion stageOrientation;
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
    __declspec(align(16)) Vec4 tmp;
    Vec4* r = (Vec4*)Quaternion::RotateVector((Vector3*)&tmp, &p->stageOrientation, (const Vector3*)localPosition);
    __declspec(align(16)) Vec4 out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}
