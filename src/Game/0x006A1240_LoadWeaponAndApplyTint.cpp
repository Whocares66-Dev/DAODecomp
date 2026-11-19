// Stand-in declarations for LoadWeaponAndApplyTint (0x006A1240)

class AnimBaseWield {
public:
    char pad0[0x10];
    unsigned char unk10;
    bool LoadWeapon(void* a2, int slot, void* a5, void* a5b, void* a6);
    bool ApplyWeaponTint(void* tint, int slot);
};

// FUNCTION: 0x006A1240
bool __cdecl LoadWeaponAndApplyTint(void* animBase, void* a2, void* tint, int slot, void* a5, void* a6)
{
    bool r = false;
    if (animBase != 0 && (((AnimBaseWield*)animBase)->unk10 & 2) != 0) {
        r = ((AnimBaseWield*)animBase)->LoadWeapon(a2, slot, a5, a5, a6);
        if (r == true) {
            ((AnimBaseWield*)animBase)->ApplyWeaponTint(tint, slot);
        }
    }
    return r;
}
