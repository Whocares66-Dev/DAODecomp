// The original translation unit of the object 0x007C33D0..0x007C3950 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "Game/ScriptConstants.h"

// FUNCTION: 0x007C33D0
void CCCombatData::SetWeaponsDrawn(unsigned char drawn, int which)
{
    switch (which)
    {
    case 0:
        mainHandDrawn = drawn;
        offHandDrawn = drawn;
        break;
    case 1:
        mainHandDrawn = drawn;
        break;
    case 2:
        offHandDrawn = drawn;
        break;
    }
}

// FUNCTION: 0x007C3410
CombatTreeSetRecord::CombatTreeSetRecord(int id, const ECBase::ECString &tree, const ECBase::ECString &overlay)
{
    weaponSet = id;
    name = tree;
    desc = overlay;
}

// The linker shared the two-string cleanup with NameRegistry::Entry40 (0x00A322A0).
CombatTreeSetRecord::~CombatTreeSetRecord()
{
}

// FUNCTION: 0x007C3490
void CCCombatData::ClearTargetIfGone()
{
    CCObject *target = g_clientExoApp->GetObjectById(attackTargetId);
    if (target != 0 && target->ForScript_IsDead() != 1)
    {
        return;
    }
    attackTargetId = -1;
}

// FUNCTION: 0x007C34C0
unsigned char CCCombatData::WeaponsDrawn()
{
    unsigned char result = 0;
    switch (weaponSetRecord.weaponSet)
    {
    case -1:
    case 0:
    case 2:
        result = mainHandDrawn;
        break;
    case 1:
    case 3:
        if (mainHandDrawn != 0 && offHandDrawn != 0)
        {
            return 1;
        }
        return 0;
    }
    return result;
}

// FUNCTION: 0x007C3500
void CCCombatData::ChooseWeaponSetRecord(
    CombatTreeSetRecord *outRecord, SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *attribute)
{
    *outRecord = s_weaponSetNone;
    Equipment *a = attribute->Get();
    CCItem *item = a->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
    if (item != 0)
    {
        if (item->GetBaseItemType() == 2)
        {
            if (item->IsTwoHanded())
            {
                *outRecord = s_weaponSetTW;
                return;
            }
            a = attribute->Get();
            item = a->slots.ItemIn(ScriptConst::INVENTORY_SLOT_OFFHAND);
            if (item != 0)
            {
                int t = item->GetBaseItemType();
                if (t == 3)
                {
                    *outRecord = s_weaponSetWS;
                    return;
                }
                if (t == 2)
                {
                    *outRecord = s_weaponSetDW;
                    return;
                }
                return;
            }
            *outRecord = s_weaponSetOW;
        }
    }
}

// FUNCTION: 0x007C3600
void CCCombatData::SetWeaponSetRecord(const CombatTreeSetRecord &record)
{
    weaponSetRecord = record;
    int id = weaponSetRecord.weaponSet;
    if (id == s_weaponSetWS.weaponSet || id == s_weaponSetOW.weaponSet)
    {
        weaponStyle = 1;
        return;
    }
    if (id == s_weaponSetDW.weaponSet)
    {
        weaponStyle = 2;
        return;
    }
    weaponStyle = id == s_weaponSetTW.weaponSet ? 3 : 0;
}

// FUNCTION: 0x007C3680
float CCCombatData::RangedSightOffset(
    SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *equipment)
{
    float offset = 0.0f;
    if (WeaponsDrawn())
    {
        Equipment *equipped = equipment->Get();
        CCItem *item = equipped->slots.ItemIn(ScriptConst::INVENTORY_SLOT_MAIN);
        if (item != 0)
        {
            int type = item->GetBaseItemType();
            if (type == 6)
            {
                offset = 0.35f;
            }
            else if (type == 5)
            {
                offset = 0.5f;
            }
        }
    }
    return offset;
}

// FUNCTION: 0x007C36E0
CGameEffect *CCCombatData::FindImpactEffect(unsigned int id)
{
    CGameEffect *result = 0;
    for (unsigned int i = 0; i < impactEffects.size(); ++i)
    {
        if (impactEffects[i]->id == id)
        {
            result = impactEffects[i];
            break;
        }
    }
    return result;
}

// FUNCTION: 0x007C3770
CGameEffect *CCCombatData::ForScript_GetAttackImpactDamageEffect(unsigned int id)
{
    CGameEffect *effect = FindImpactEffect(id);
    if (effect != 0)
        impactEffects.RemoveValue(effect);
    return effect;
}

// FUNCTION: 0x007C37A0
CCCombatData::CCCombatData() : impactEffects(0)
{
    combatState = 0;
    attackTargetId = 0xffffffff;
    mainHandDrawn = 0;
    offHandDrawn = 0;
    templateWeaponsDrawn = 0;
    unk58 = 0;
    aimLoopDuration = 0;
    weaponStyle = 0;
    attackDuration = 0;
    impactEffects.ReserveIfAboveSize(5);
}

// FUNCTION: 0x007C3840
void CCCombatData::StoreImpactEffect(CGameEffect *effect)
{
    if (effect)
    {
        impactEffects.push_back(effect);
        if (impactEffects.size() > 5)
        {
            if (impactEffects[0])
            {
                delete *impactEffects.At(0);
                *impactEffects.At(0) = 0;
            }
            impactEffects.RemoveAt(0);
        }
    }
}

// FUNCTION: 0x007C38D0
CCCombatData::~CCCombatData()
{
    impactEffects.DeleteAllVirtual(0);
}

// FUNCTION: 0x00AD2F20 `dynamic initializer for 'CCCombatData::s_weaponSetNone''
// FUNCTION: 0x00AD8710 `dynamic atexit destructor for 'CCCombatData::s_weaponSetNone''
const CombatTreeSetRecord CCCombatData::s_weaponSetNone(-1, L"", L"");

// FUNCTION: 0x00AD2FC0 `dynamic initializer for 'CCCombatData::s_weaponSetOW''
// FUNCTION: 0x00AD8720 `dynamic atexit destructor for 'CCCombatData::s_weaponSetOW''
const CombatTreeSetRecord CCCombatData::s_weaponSetOW(0, L"OW.anb", L"OWOverlay.anb");

// FUNCTION: 0x00AD3060 `dynamic initializer for 'CCCombatData::s_weaponSetWS''
// FUNCTION: 0x00AD8730 `dynamic atexit destructor for 'CCCombatData::s_weaponSetWS''
const CombatTreeSetRecord CCCombatData::s_weaponSetWS(1, L"WS.anb", L"WSOverlay.anb");

// FUNCTION: 0x00AD3100 `dynamic initializer for 'CCCombatData::s_weaponSetTW''
// FUNCTION: 0x00AD8740 `dynamic atexit destructor for 'CCCombatData::s_weaponSetTW''
const CombatTreeSetRecord CCCombatData::s_weaponSetTW(2, L"TW.anb", L"TWOverlay.anb");

// FUNCTION: 0x00AD31A0 `dynamic initializer for 'CCCombatData::s_weaponSetDW''
// FUNCTION: 0x00AD8750 `dynamic atexit destructor for 'CCCombatData::s_weaponSetDW''
const CombatTreeSetRecord CCCombatData::s_weaponSetDW(3, L"DW.anb", L"DWOverlay.anb");
