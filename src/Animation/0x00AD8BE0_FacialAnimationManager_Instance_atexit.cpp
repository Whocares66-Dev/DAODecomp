// Candidate for 0x00AD8BE0 FacialAnimationManager_Instance_atexit.

namespace FacialAnimation {
class FacialAnimationManager {
public:
    ~FacialAnimationManager();
    struct Get {
        static FacialAnimationManager s_instance;
    };
};
}

// FUNCTION: 0x00AD8BE0
void FacialAnimationManager_Instance_atexit(void)
{
    FacialAnimation::FacialAnimationManager::Get::s_instance.~FacialAnimationManager();
}
