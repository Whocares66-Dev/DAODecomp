// Candidate for 0x00402000 EclipseGame::ShutdownFacialAnimation.

namespace FacialAnimation {
class FacialAnimationManager {
public:
    static FacialAnimationManager* Get();
    virtual void unk0();
    virtual void unk4();
    virtual void unk8();
    virtual bool unkC();
};
}

class EclipseGame {
public:
    bool ShutdownFacialAnimation();
};

// FUNCTION: 0x00402000
bool EclipseGame::ShutdownFacialAnimation()
{
    return FacialAnimation::FacialAnimationManager::Get()->unkC();
}
