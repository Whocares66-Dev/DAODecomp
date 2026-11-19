// Candidate for 0x00810310 Animation::AnimationManager::SetTimeScale. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class AnimationManager {
public:
    int pad0[0x98 / 4];
    double timeScale;
    void SetTimeScale(double scale);
};
}

// FUNCTION: 0x00810310
void Animation::AnimationManager::SetTimeScale(double scale) {
    timeScale = scale;
}
