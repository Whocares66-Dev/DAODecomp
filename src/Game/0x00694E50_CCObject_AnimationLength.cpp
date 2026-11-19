class AnimBase {
public:
    int GetNodeLengthById(int id);
};

class CCObject {
public:
    int pad0[0x55];
    AnimBase* animBase;
    int AnimationLength(int id);
};

// FUNCTION: 0x00694E50
int CCObject::AnimationLength(int id)
{
    if (animBase != 0) {
        return animBase->GetNodeLengthById(id);
    }
    return 0;
}
