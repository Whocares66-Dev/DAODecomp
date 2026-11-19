// Candidate for 0x007CF6B0 EC::Cutscene::Actor::SetStageLocalOrientation.

class Quaternion {
public:
    static Quaternion* Multiply(Quaternion* out, Quaternion* a, float* b);
    float x, y, z, w;
};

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
    Quaternion local;
    SetOrientation(Quaternion::Multiply(&local, &player->stageOrientation, orientation), storeBase);
}
