// Candidate for 0x0069E7B0 CCCreature::GetHandWeaponSoundMaterial.

class CCCreature {
public:
    int pad0[0x938 / 4];                 // 0x000 - 0x937
    unsigned int mainHandSoundMaterial;  // 0x938
    unsigned int offHandSoundMaterial;   // 0x93C
    bool SwingIsMainHand(void* event);
    unsigned int GetHandWeaponSoundMaterial(void* event, unsigned char* hand);
};

// FUNCTION: 0x0069E7B0
unsigned int CCCreature::GetHandWeaponSoundMaterial(void* event, unsigned char* hand)
{
    unsigned char isMain;
    if (hand != 0)
    {
        isMain = *hand;
    }
    else
    {
        isMain = SwingIsMainHand(event);
    }
    if (isMain != 0)
    {
        return mainHandSoundMaterial;
    }
    return offHandSoundMaterial;
}
