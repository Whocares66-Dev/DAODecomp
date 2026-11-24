// Candidate for 0x007CF6B0 EC::Cutscene::Actor::SetStageLocalOrientation.

#include "Quaternion.h"  // verified class header (tools/adopt.py)
class CutscenePlayer {
public:
    int pad0[0xB0 / 4];
    Quaternion stageOrientation;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void SetOrientation(void* quaternion, int storeAlso);
    void SetStageLocalOrientation(float* orientation, int storeBase);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007CF6B0
void EC::Cutscene::Actor::SetStageLocalOrientation(float* orientation, int storeBase)
{
    Quaternion product;
    SetOrientation(Quaternion::Multiply(&product, player->stageOrientation, *(Quaternion*)orientation), storeBase);
}
