class AnimModelLods;

class AnimBase {
public:
    char pad0[0x18];
    AnimModelLods* modelLods;
    void RequestModelLod(int lod, bool keep, bool async);
};

class AnimModelLods {
public:
    void FUN_00A686E0(int lod, bool keep, bool async);
};

class AnimBaseWield : public AnimBase {
public:
    char pad1[0x230 - sizeof(AnimBase)];
    AnimModelLods* weaponLods[2];
    void RequestModelLod(int lod, bool keep, bool async);
};

// FUNCTION: 0x00A66A40
void AnimBaseWield::RequestModelLod(int lod, bool keep, bool async)
{
    AnimBase::RequestModelLod(lod, keep, async);
    AnimModelLods** p = weaponLods;
    for (int i = 2; i != 0; --i) {
        (*p)->FUN_00A686E0(lod, keep, async);
        ++p;
    }
}
