#include <xmmintrin.h>
#include "Quaternion.h"  // verified class header (tools/adopt.py)

class CutscenePlayer {
public:
    int pad0[0xa0 / 4];
    Math::Vector4f stagePosition;
    Quaternion stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetModelPlace(Math::Vector4f* position, unsigned char storeBase);
    void SetStagePlace(const Math::Vector4f* localPosition, int flag);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007D0660
void EC::Cutscene::Actor::SetStagePlace(const Math::Vector4f* localPosition, int flag)
{
    CutscenePlayer* p = player;
    Math::Vector4f tmp;
    Math::Vector4f* r = (Math::Vector4f*)Quaternion::RotateVector((Vector3*)&tmp, &p->stageOrientation, (const Vector3*)localPosition);
    Math::Vector4f out;
    _mm_store_ps(&out.x, _mm_add_ps(_mm_load_ps(&p->stagePosition.x), _mm_load_ps(&r->x)));
    SetModelPlace(&out, (unsigned char)flag);
}
