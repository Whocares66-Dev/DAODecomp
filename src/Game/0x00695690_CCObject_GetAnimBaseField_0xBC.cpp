// Candidate for 0x00695690 CCObject::GetAnimBaseField_0xBC.

class AnimBase {
public:
    int pad0[0x2F];
    int rootMotionClipTimeMs;
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    int GetAnimBaseField_0xBC();
};

// FUNCTION: 0x00695690
int CCObject::GetAnimBaseField_0xBC()
{
    if (animBase != 0) {
        return animBase->rootMotionClipTimeMs;
    }
    return 0;
}
