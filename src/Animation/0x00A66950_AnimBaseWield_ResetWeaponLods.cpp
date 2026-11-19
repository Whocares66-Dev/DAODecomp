// Candidate for 0x00A66950 AnimBaseWield::ResetWeaponLods.

class AnimModelLods {
public:
    void Reset();
};

class AnimBaseWield {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    void ResetWeaponLods(unsigned char slot);
};

// FUNCTION: 0x00A66950
void AnimBaseWield::ResetWeaponLods(unsigned char slot)
{
    if (slot >= 3 && slot <= 4) {
        unsigned char idx = slot - 3;
        weaponLods[idx]->Reset();
    }
}
