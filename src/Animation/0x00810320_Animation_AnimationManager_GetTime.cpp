// Candidate for 0x00810320 Animation::AnimationManager::GetTime.

namespace Animation {
class AnimationManager {
public:
    double GetTime(bool game);
    int pad0[0x70 / 4];
    double time70;
    double time78;
};
}

// FUNCTION: 0x00810320
double Animation::AnimationManager::GetTime(bool game)
{
    if (game) {
        return time78;
    }
    return time70;
}
