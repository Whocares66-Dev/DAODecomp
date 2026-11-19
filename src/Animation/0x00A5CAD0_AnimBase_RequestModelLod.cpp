class AnimModelLods;

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void RequestModelLod();
};

class AnimModelLods {
public:
    void FUN_00A686E0();
};

// FUNCTION: 0x00A5CAD0
void AnimBase::RequestModelLod()
{
    modelLods->FUN_00A686E0();
}
