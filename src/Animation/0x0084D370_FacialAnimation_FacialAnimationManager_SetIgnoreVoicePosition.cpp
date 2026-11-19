// Candidate for 0x0084D370 FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xc8 / 4];
    unsigned char ignoreVoicePosition;
    void SetIgnoreVoicePosition(unsigned char flag);
};
}

// FUNCTION: 0x0084D370
void FacialAnimation::FacialAnimationManager::SetIgnoreVoicePosition(unsigned char flag)
{
    ignoreVoicePosition = flag;
}
