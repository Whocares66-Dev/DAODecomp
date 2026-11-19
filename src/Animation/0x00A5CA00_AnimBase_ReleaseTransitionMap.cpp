// Candidate for 0x00A5CA00 AnimBase::ReleaseTransitionMap.

class AnimTbi {
public:
    void Release();
};

class AnimBase {
public:
    char pad0[0xf0];
    AnimTbi* transitionMap;
    void ReleaseTransitionMap();
};

// FUNCTION: 0x00A5CA00
void AnimBase::ReleaseTransitionMap()
{
    if (transitionMap != 0) {
        transitionMap->Release();
        transitionMap = 0;
    }
}
