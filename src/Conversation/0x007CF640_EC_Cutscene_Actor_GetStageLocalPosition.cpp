#include <xmmintrin.h>

struct __declspec(align(16)) Vec4 {
    float x;
    float y;
    float z;
    float w;
};

class Quaternion {
public:
    float x;
    float y;
    float z;
    float w;
    Quaternion* Conjugate(Quaternion* __restrict out);
    static void RotateVector(float* out, Quaternion* q, Vec4* v);
};

class CutscenePlayer {
public:
    char pad0[0xA0];
    Vec4 stagePosition;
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
    const Vec4* st = &player->stagePosition;
    Quaternion inv;
    Vec4 buf;
    Vec4* pos = GetPosition(&buf);
    Vec4 diff;
    _mm_store_ps(&diff.x, _mm_sub_ps(*(const __m128*)pos, _mm_load_ps(&st->x)));
    Quaternion::RotateVector(out, player->stageOrientation.Conjugate(&inv), &diff);
    return out;
}
