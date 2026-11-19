// Candidate for 0x00695DE0 CCObject::GetModelLodLevel.

class AnimBase {
public:
    int pad0[0x150 / 4];
    int ownerLodLevel;
};

class CCObject {
public:
    int pad0[0xE4 / 4];
    AnimBase* animBase;
    int GetModelLodLevel();
};

// FUNCTION: 0x00695DE0
int CCObject::GetModelLodLevel()
{
    int r = -1;
    if (animBase != 0) {
        r = animBase->ownerLodLevel;
    }
    return r;
}
