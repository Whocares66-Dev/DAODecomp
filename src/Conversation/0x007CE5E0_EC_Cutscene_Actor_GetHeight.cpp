// Candidate for 0x007CE5E0 EC::Cutscene::Actor::GetHeight.

namespace EC {
namespace Cutscene {
class Actor {
public:
    float GetHeight();
    void* GetAppearanceRecord();

    int pad0[0x64 / 4];
    float fov;
};
}
}

// FUNCTION: 0x007CE5E0
float EC::Cutscene::Actor::GetHeight()
{
    void* rec = GetAppearanceRecord();
    if (rec != 0) {
        return *(float*)((char*)rec + 0x64);
    }
    return 1.75f;
}
