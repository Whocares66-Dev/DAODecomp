class AnimTbi {
public:
    static AnimTbi* Acquire(void* name);
};

class AnimBase {
public:
    char pad0[0xf0];
    AnimTbi* transitionMap;
    void ReleaseTransitionMap();
    void LoadTransitionMap(void* name);
};

// FUNCTION: 0x00A5D5A0
void AnimBase::LoadTransitionMap(void* name)
{
    AnimTbi* tbi = AnimTbi::Acquire(name);
    if (transitionMap != 0) {
        ReleaseTransitionMap();
    }
    transitionMap = tbi;
}
