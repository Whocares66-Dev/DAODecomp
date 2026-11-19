// Candidate for 0x00695700 CCObject::GetNextAnimation.

class AnimBase {
public:
    int pad0[0x50];
    int unk140;
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    int GetNextAnimation();
};

// FUNCTION: 0x00695700
int CCObject::GetNextAnimation()
{
    if (animBase != 0)
        return animBase->unk140;
    return 0;
}
