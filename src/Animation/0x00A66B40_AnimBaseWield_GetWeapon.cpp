class AnimModelLods {
public:
    int unk0;
    int unk4;
};

class AnimBaseWield {
public:
    char pad0[0x224];
    AnimModelLods* weaponLods[5];
    int GetWeapon(int slot);
};

// FUNCTION: 0x00A66B40
int AnimBaseWield::GetWeapon(int slot)
{
    if ((unsigned)(slot - 3) <= 1) {
        int r = 0;
        AnimModelLods* w = weaponLods[slot];
        if (w) {
            r = w->unk4;
        }
        return r;
    }
    return 0;
}
