class AnimModelLods {
public:
    void FUN_00A67CF0();
};

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void ReleaseModelLod();
};

// FUNCTION: 0x00A5CA50
void AnimBase::ReleaseModelLod()
{
    modelLods->FUN_00A67CF0();
}
