// Candidate for 0x0069E910 CCCreature::BuildProjectileFireSoundKey. Check: python tools/daocheck.py <this file>

class CCCreature {
public:
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
    bool BuildProjectileFireSoundKey(void* event, void* key);
};

// FUNCTION: 0x0069E910
bool CCCreature::BuildProjectileFireSoundKey(void* event, void* key)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x85e1df32;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}
