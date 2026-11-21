// Candidate for 0x006A64B0 CCCreature::HandleEquipAnimationEvent. Check: python tools/daocheck.py <this file>

class CAppearance;
class AnimBaseWield;

#include "CRules.h"

extern CRules* g_rules;

class CAppearance {
public:
    unsigned short GetSlotBaseItem(unsigned char slot);
};

bool AttachWeaponPart(AnimBaseWield* param_1, CAppearance* param_2, unsigned char param_3, unsigned char param_4);

class CCCreature {
public:
    char pad0[0x154];
    AnimBaseWield* unk154;      // 0x154
    char pad1[0x7B0 - 0x158];
    CAppearance* appearance;    // 0x7B0

    void UpdateWeaponTrees(unsigned char isEquip, int eventId);
    void SetSoundMaterials(bool keepFootstepAndSize);
    void HandleEquipAnimationEvent(unsigned int eventId);
};

// FUNCTION: 0x006A64B0
void CCCreature::HandleEquipAnimationEvent(unsigned int eventId)
{
    unsigned int id = eventId;
    unsigned char local_12 = 0;
    unsigned char local_11 = 0;
    g_rules->GetBool(0x5f, id, 0x1bfdf3bc, &local_11);
    g_rules->GetBool(0x5f, id, 0x6dbfe040, &local_12);
    unsigned char slot = (local_12 == 0) + 3;
    unsigned char value = 0;
    if (appearance != 0)
    {
        unsigned int row = appearance->GetSlotBaseItem(slot);
        int a4, a3, a1, a2;
        a1 = -1; a2 = -1; a4 = -1; a3 = -1;
        if (g_rules->GetInt(6, row, 0x7083f7d4, &a1) &&
            g_rules->GetInt(6, row, 0xa4c2c80b, &a2) &&
            g_rules->GetInt(6, row, 0x9cc4a4af, &a3) &&
            g_rules->GetInt(6, row, 0x48859b70, &a4))
        {
            if (local_11 != 0)
                value = (local_12 != 0) ? (unsigned char)a4 : (unsigned char)a3;
            else
                value = (local_12 != 0) ? (unsigned char)a1 : (unsigned char)a2;
        }
    }
    AttachWeaponPart(unk154, appearance, slot, value);
    value = (id == 3 || id == 4);
    UpdateWeaponTrees(value, id);
    SetSoundMaterials(true);
}



