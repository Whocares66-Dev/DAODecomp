namespace GdaTables {
unsigned int __cdecl GetAnimTransitionTo(unsigned int animId);
}

class AnimBase {
public:
    bool IsAnimationLooping(unsigned int animId);
    void SetNextAnimationIfNotLooping(unsigned int animId);

    char pad0[0x140];
    int nextAnimId;
};

// FUNCTION: 0x00A5F480
void AnimBase::SetNextAnimationIfNotLooping(unsigned int animId)
{
    if (!IsAnimationLooping(animId)) {
        unsigned int t = GdaTables::GetAnimTransitionTo(animId);
        if (t != 0) {
            nextAnimId = (unsigned short)t;
        }
    }
}
