// Candidate for 0x0069E8E0 CCCreature::BuildProjectileLoadSoundKey.

class CCCreature {
public:
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
    bool BuildProjectileLoadSoundKey(void* event, void* key);
};

// FUNCTION: 0x0069E8E0
bool CCCreature::BuildProjectileLoadSoundKey(void* event, void* key)
{
    unsigned int* k = (unsigned int*)key;
    k[0] = 3;
    k[1] = 0x5ff7e447;
    k[2] = GetHandWeaponSoundMaterial(event, 0);
    return true;
}
