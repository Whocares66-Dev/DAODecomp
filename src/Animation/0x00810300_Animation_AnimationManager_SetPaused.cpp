// Candidate for 0x00810300 Animation::AnimationManager::SetPaused. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace Animation {
class AnimationManager {
public:
    void SetPaused(unsigned char paused);
    int pad0[0x94 / 4];
    unsigned char unk94;
};
}

// FUNCTION: 0x00810300
void Animation::AnimationManager::SetPaused(unsigned char paused)
{
    unk94 = paused;
}
