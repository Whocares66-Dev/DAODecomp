// Candidate for 0x00694FC0 CCObject::HasAnimationModel.

class AnimBase {
public:
    bool HasSceneInstance();
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    unsigned char HasAnimationModel();
};

// FUNCTION: 0x00694FC0
unsigned char CCObject::HasAnimationModel()
{
    if (animBase != 0) {
        return animBase->HasSceneInstance();
    }
    return 0;
}
