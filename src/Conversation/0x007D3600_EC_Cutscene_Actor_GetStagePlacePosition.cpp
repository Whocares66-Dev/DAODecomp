class Stage {
public:
    void GetPlacePose(void* tag, float* position, float* orientation);
};

class CutscenePlayer {
public:
    int pad0[0xC4 / 4];
    Stage stageData;
};

namespace EC {
namespace Cutscene {
class Actor {
public:
    void* GetStagePlacePosition(void* out, void* placeTag);

    int pad0[0x150 / 4];
    CutscenePlayer* player;
};
}
}

// FUNCTION: 0x007D3600
void* EC::Cutscene::Actor::GetStagePlacePosition(void* out, void* placeTag)
{
    float* position = (float*)out;
    __declspec(align(16)) float orientation[3];
    CutscenePlayer* p = player;
    position[0] = 0.0f;
    position[1] = 0.0f;
    position[2] = 0.0f;
    p->stageData.GetPlacePose(placeTag, position, orientation);
    return out;
}
