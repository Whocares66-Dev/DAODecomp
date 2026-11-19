class CCCreature {
public:
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
    bool BuildEquipSoundKey(void* event, void* key, int right);
};

// FUNCTION: 0x0069E970
bool CCCreature::BuildEquipSoundKey(void* event, void* key, int right)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0xf8eb75ab;
    unsigned int m = GetHandWeaponSoundMaterial(event, (unsigned char*)&right);
    k[2] = m;
    return true;
}
