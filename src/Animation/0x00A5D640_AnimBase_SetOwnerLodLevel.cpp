class AnimModelLods {
public:
    char pad0[0xb4];
    int unkB4;
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    char pad1[0x150 - 0x1c];
    int ownerLodLevel;
    void SetOwnerLodLevel(int level);
};

// FUNCTION: 0x00A5D640
void AnimBase::SetOwnerLodLevel(int level)
{
    ownerLodLevel = level;
    if (modelLods != 0) {
        modelLods->unkB4 = level;
    }
}
