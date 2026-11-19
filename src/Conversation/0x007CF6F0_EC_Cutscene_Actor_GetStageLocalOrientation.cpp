// Candidate for 0x007CF6F0 EC::Cutscene::Actor::GetStageLocalOrientation. Check: python tools/daocheck.py <this file>

class Quaternion {
public:
    float* Conjugate(float* out);
    static float* Multiply(float* out, float* a, void* b);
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
    void* GetOrientation(void* outQuaternion);
    float* GetStageLocalOrientation(float* out);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007CF6F0
float* EC::Cutscene::Actor::GetStageLocalOrientation(float* out)
{
    float local_20[4];
    float local_10[4];
    Quaternion::Multiply(out, player->stageOrientation.Conjugate(local_10), GetOrientation(local_20));
    return out;
}
