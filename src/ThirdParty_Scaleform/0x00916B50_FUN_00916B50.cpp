class AnimBase {
public:
    int pad0[0x12];
    int currentAnimId;
};

class CCObject {
public:
    int pad0[4];
    AnimBase* animBase;
    int GetPlayingAnimation();
};

// FUNCTION: 0x00916B50
int CCObject::GetPlayingAnimation()
{
    if (animBase != 0) {
        return animBase->currentAnimId;
    }
    return 0;
}
