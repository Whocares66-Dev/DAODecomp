// Candidate for 0x007CF6F0 EC::Cutscene::Actor::GetStageLocalOrientation. Check: python tools/daocheck.py <this file>

#include "Quaternion.h"  // verified class header (tools/adopt.py)

__forceinline void* operator new(unsigned int, Quaternion* p) { return p; }

class CutscenePlayer {
public:
    int pad0[0xB0 / 4];
    Quaternion stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    Quaternion* GetOrientation(Quaternion* outQuaternion);
    float* GetStageLocalOrientation(float* out);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007CF6F0
float* EC::Cutscene::Actor::GetStageLocalOrientation(float* out)
{
    Quaternion local_20;
    typedef Quaternion (Quaternion::*ConjugateValue)();
    ConjugateValue conjugate = reinterpret_cast<ConjugateValue>(&Quaternion::Conjugate);
    __assume(out != 0);
    new ((Quaternion*)out) Quaternion(Quaternion::Multiply(
        (player->stageOrientation.*conjugate)(),
        *GetOrientation(&local_20)));
    return out;
}

