// Candidate for 0x006A6690 CCCreature::ApplyGhostVfxToItem.

class CDataArrays {
public:
    int pad0[0x28 / 4];
    void SetInteger(int index, int value);
};

class CGameEffect : public CDataArrays {
public:
    CGameEffect(int kind);
    int durationType;            // 0x28
    int pad1[(0x44 - 0x2C) / 4];
    int abilityId;               // 0x44
    char pad2[0x7C - 0x48];
    static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId);
};

class SEffectsHolder {
public:
    virtual void vf0();
    int AddEffect(void* effect);
};

namespace SmartData {
class Attribute {
public:
    int Get();
};
}

// FUNCTION: 0x006A6690
void __cdecl ApplyGhostVfxToItem(void* item)
{
    CGameEffect* effect = new CGameEffect(4);
    if (effect != 0)
    {
        effect->durationType = 4;
        effect->SetInteger(0, 0xbbf);
        effect->abilityId = 0x249f4;
        int creatorId = ((SmartData::Attribute*)((char*)item + 4))->Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        ((SEffectsHolder*)((char*)item + 0x70))->AddEffect(effect);
    }
}
