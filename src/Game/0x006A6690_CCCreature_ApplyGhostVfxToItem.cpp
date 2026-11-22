// Candidate for 0x006A6690 CCCreature::ApplyGhostVfxToItem.

// Declare the static helper defined in 0x0079F410 without changing the header's layout.
#define SetCreator(id) SetCreator(id); static void __cdecl SetCreatorFromObjectId(CGameEffect* effect, int creatorId)
#include "SEffectsHolder.h"
#undef SetCreator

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
        *(int*)((char*)effect + 0x44) = 0x249f4; // abilityId
        int creatorId = ((SmartData::Attribute*)((char*)item + 4))->Get();
        CGameEffect::SetCreatorFromObjectId(effect, creatorId);
        ((SEffectsHolder*)((char*)item + 0x70))->AddEffect(effect);
    }
}
