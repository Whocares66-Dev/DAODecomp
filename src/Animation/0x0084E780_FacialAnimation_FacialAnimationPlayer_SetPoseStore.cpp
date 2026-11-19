// Candidate for 0x0084E780 FacialAnimation::FacialAnimationPlayer::SetPoseStore. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace FacialAnimation {
class FacialAnimationPlayer {
public:
    char pad0[0x24];
    void* poseStore;
    bool SetPoseStore(void* store);
};
}

// FUNCTION: 0x0084E780
bool FacialAnimation::FacialAnimationPlayer::SetPoseStore(void* store)
{
    poseStore = store;
    return true;
}
