// Candidate for 0x0084DCB0 FacialAnimation::FacialAnimationManager::Get.

namespace FacialAnimation {
class FacialAnimationManager {
public:
    int pad0[0xa8 / 4];
    int mutexA8;
    int pad1[(0xcc - 0xac) / 4];
    FacialAnimationManager();
    ~FacialAnimationManager();
    static FacialAnimationManager* Get();
};
}

// FUNCTION: 0x0084DCB0
FacialAnimation::FacialAnimationManager* FacialAnimation::FacialAnimationManager::Get()
{
    static FacialAnimationManager s_instance;
    return &s_instance;
}
