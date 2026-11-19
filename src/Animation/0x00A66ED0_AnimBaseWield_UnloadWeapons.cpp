// Candidate for 0x00A66ED0 AnimBaseWield::UnloadWeapons.

class AnimModelLods {
public:
    void Reset();
};

class AnimBaseWield {
public:
    char pad0[0x230];
    AnimModelLods* weaponLods[2];
    void DetachWeapon(int slot);
    void UnloadWeapons();
};

// FUNCTION: 0x00A66ED0
void AnimBaseWield::UnloadWeapons()
{
    for (int i = 0; i < 2; ++i) {
        DetachWeapon(i + 3);
        weaponLods[i]->Reset();
    }
}
