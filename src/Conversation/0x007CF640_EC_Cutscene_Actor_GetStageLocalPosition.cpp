#include <xmmintrin.h>
#include "Quaternion.h"

typedef __declspec(align(16)) Vec4 AlignedVec4;

class CutscenePlayer {
public:
    char pad0[0xA0];
    AlignedVec4 stagePosition;
    Quaternion stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    float* GetStageLocalPosition(float* out);
    Vec4* GetPosition(Vec4* outPosition);

    char pad0[0x150];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007CF640
float* EC::Cutscene::Actor::GetStageLocalPosition(float* out)
{
    typedef Quaternion* (Quaternion::*ConjugateWithResult)(Quaternion*);
    ConjugateWithResult conjugate = reinterpret_cast<ConjugateWithResult>(&Quaternion::Conjugate);
    const Vec4* st = &player->stagePosition;
    Quaternion inv;
    AlignedVec4 buf;
    Vec4* pos = GetPosition(&buf);
    AlignedVec4 diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(*(const __m128*)pos, _mm_load_ps(&st->x)));
    Quaternion::RotateVector((Vector3*)out, (player->stageOrientation.*conjugate)(&inv), (const Vector3*)&diff);
    return out;
}

