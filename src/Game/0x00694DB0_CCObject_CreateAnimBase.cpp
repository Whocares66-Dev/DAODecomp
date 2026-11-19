// Candidate for 0x00694DB0 CCObject::CreateAnimBase.

class AnimBase {
public:
    static AnimBase* Create(int arg);
};

class CCObject {
public:
    int pad0[0x154 / 4];
    AnimBase* animBase;
    int pad1[(0x258 - 0x158) / 4];
    unsigned char animBaseCreated;
    bool CreateAnimBase(int arg);
};

// FUNCTION: 0x00694DB0
bool CCObject::CreateAnimBase(int arg)
{
    bool wasCreated = animBaseCreated == 0;
    animBaseCreated = 1;
    if (animBase == 0) {
        animBase = AnimBase::Create(arg);
    }
    return wasCreated;
}
