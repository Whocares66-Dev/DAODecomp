// Candidate for 0x00A669C0 AnimBaseWield::LodLevelFromBand.

class AnimModelLods {
public:
    char pad0[0];
};

class AnimBase {
public:
    char LodLevelFromBand(int a, int b);
    void ReloadModel(int arg);
};

class AnimBaseWield : public AnimBase {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    char LodLevelFromBand(int a, int b);
};

// FUNCTION: 0x00A669C0
char AnimBaseWield::LodLevelFromBand(int a, int b)
{
    char r = AnimBase::LodLevelFromBand(a, b);
    if (r) {
        for (int i = 0; i < 2; ++i) {
            ((AnimBase*)weaponLods[i])->ReloadModel(b);
        }
    }
    return r;
}
