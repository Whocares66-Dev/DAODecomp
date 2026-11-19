// Candidate for 0x006A6640 CCCreature::RefreshWieldedWeapons.

class CCCombatData {
public:
    unsigned char WeaponsDrawn();
};

class CCCreature {
public:
    char pad0[0xC60];
    CCCombatData* combatData;  // 0xC60
    void HandleEquipAnimationEvent(unsigned int eventId);
    void UpdateWeaponTrees(int isEquip, int eventId);
    void RefreshWieldedWeapons(int slot);
};

// FUNCTION: 0x006A6640
void CCCreature::RefreshWieldedWeapons(int slot)
{
    bool bVar1;
    unsigned char cVar2;

    cVar2 = combatData->WeaponsDrawn();
    if (slot == 0 || slot == 1)
    {
        bVar1 = true;
    }
    else
    {
        bVar1 = false;
    }
    if (cVar2 != 0 && !bVar1)
    {
        HandleEquipAnimationEvent(3);
        HandleEquipAnimationEvent(4);
        return;
    }
    UpdateWeaponTrees(0, 0);
}
