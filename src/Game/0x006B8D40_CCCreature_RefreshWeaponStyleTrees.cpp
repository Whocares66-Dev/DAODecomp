#include "CombatTreeSetRecord.h" // verified class header (tools/adopt.py)
namespace NameRegistry
{
class Entry40 : public CombatTreeSetRecord
{
  public:
    ~Entry40();
};
} // namespace NameRegistry

class CCCombatData
{
  public:
    void ChooseWeaponSetRecord(CombatTreeSetRecord *outRecord, void *equipment);
    NameRegistry::Entry40 GetVectorCopy_0x1C();
    void SetWeaponSetRecord(CombatTreeSetRecord *record);
};

class CCCreature
{
  public:
    char pad0[0xBE0];
    int equipment[4]; // 0xBE0
    char pad1[0xC60 - 0xBF0];
    CCCombatData *combatData; // 0xC60
    bool ForScript_IsHumanoid();
    void ApplyAnimationTree(int kind, const ECBase::ECString &name, int flag);
    void RefreshWeaponStyleTrees();
};

// FUNCTION: 0x006B8D40
void CCCreature::RefreshWeaponStyleTrees()
{
    if (ForScript_IsHumanoid())
    {
        NameRegistry::Entry40 rec;
        combatData->ChooseWeaponSetRecord(&rec, equipment);
        NameRegistry::Entry40 cur = combatData->GetVectorCopy_0x1C();
        if (rec.weaponSet != cur.weaponSet)
        {
            combatData->SetWeaponSetRecord(&rec);
            ApplyAnimationTree(2, cur.name, 0);
            ApplyAnimationTree(2, cur.desc, 0);
            ApplyAnimationTree(0, rec.name, 0);
            ApplyAnimationTree(0, rec.desc, 0);
        }
    }
}
