class AnimModelOwner {
public:
    int pad0[0x54];
    int lodLevel;
};

class AnimModelLods {
public:
    AnimModelOwner* owner;
    int GetOwnerLodLevel();
};

// FUNCTION: 0x00A67AB0
int AnimModelLods::GetOwnerLodLevel()
{
    int result = 3;
    int lod = owner->lodLevel;
    if (lod != -1) {
        result = lod;
    }
    return result;
}
