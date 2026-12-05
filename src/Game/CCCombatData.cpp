// The original translation unit of the object 0x006A4450..0x007C3950 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/GamePCH.h"
#include "WeaponSetRecord.h"
#include "CombatTreeSetRecord.h"
#include "CCCombatData.h"
#include "CClientExoApp.h"
#include "CCItem.h"
#include "CCObject.h"
#include "CGameEffect.h"
#include "Equipment.h"
#include "StringPairEntry.h"
#include "ThreatEntry.h"
#include "ECBase/ECDynArrayOps.h"
// Script backend entry points on their owning classes.
#include "ECBase/ECDynArray.h"
#include "ECBase/ECString.h"
#include "CAppearance.h"
#include "CCCreature.h"
#include "CCCreatureStats.h"
#include "CCPlayer.h"
#include "CScriptEvent.h"
#include "CItem.h"
#include "CommandParameterBlock.h"
#include "CRules.h"
#include "CScriptLocation.h"
#include "Command.h"
#include "CooldownEntry.h"
#include "CooldownManager.h"
#include "CreatureAbilities.h"
#include "EclipseGame.h"
#include "GUI/GUILoading.h"
#include "MessageRegistry.h"
#include "OnlineFeatures.h"
#include "QuickslotEntry.h"
#include "ScriptVariableTable.h"
#include "SetFullScreenGUIMessage.h"
#include "SlotItemLocation.h"
#include "WorldMap.h"
#include <intrin.h>
#include <xmmintrin.h>
#include "SmartData/Attribute.h"
#include "CCParty.h"
#include "CVirtualMachine.h"
#include "ClientScriptCommand.h"
#pragma intrinsic(_ReadWriteBarrier)

extern const int DAT_00B5940C;

extern ECBase::ECString g_emptyString;

extern CRules *g_rules;

template __declspec(noinline) CScriptEvent::ResourceName *ECBase::ECDynArray<CScriptEvent::ResourceName>::GetOrDefault(
    unsigned int);

template __declspec(noinline) void std::vector<CScriptEvent::ResourceName>::resize(size_type);

// From src/Game/0x006A4450_CombatTreeSetRecord_CombatTreeSetRecord.cpp
// FUNCTION: 0x006A4450
CombatTreeSetRecord::CombatTreeSetRecord()
{
    weaponSet = CCCombatData::s_weaponSetNone.styleId;
    name = CCCombatData::s_weaponSetNone.nameA;
    desc = CCCombatData::s_weaponSetNone.nameB;
}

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

// From src/Game/0x007C3410_WeaponSetRecord_WeaponSetRecord.cpp
// FUNCTION: 0x007C3410
WeaponSetRecord::WeaponSetRecord(int id, const ECBase::ECString &tree, const ECBase::ECString &overlay)
{
    styleId = id;
    nameA = tree;
    nameB = overlay;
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
void CCCombatData::ChooseWeaponSetRecord(void *outRecord, void *equipment)
{
    WeaponSetRecord *r = static_cast<WeaponSetRecord *>(outRecord);
    r->styleId = s_weaponSetNone.styleId;
    r->nameA = s_weaponSetNone.nameA;
    r->nameB = s_weaponSetNone.nameB;
    typedef SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> EquipmentAttribute;
    EquipmentAttribute *attribute = static_cast<EquipmentAttribute *>(equipment);
    Equipment *a = attribute->Get();
    CCItem *item = a->slots.ItemIn(0);
    if (item != 0)
    {
        if (item->GetBaseItemType() == 2)
        {
            if (item->IsTwoHanded())
            {
                r->styleId = s_weaponSetTW.styleId;
                r->nameA = s_weaponSetTW.nameA;
                r->nameB = s_weaponSetTW.nameB;
                return;
            }
            a = attribute->Get();
            item = a->slots.ItemIn(1);
            if (item != 0)
            {
                int t = item->GetBaseItemType();
                if (t == 3)
                {
                    ((StringPairEntry *)outRecord)->operator=(reinterpret_cast<const StringPairEntry &>(s_weaponSetWS));
                    return;
                }
                if (t == 2)
                {
                    ((StringPairEntry *)outRecord)->operator=(reinterpret_cast<const StringPairEntry &>(s_weaponSetDW));
                    return;
                }
                return;
            }
            ((StringPairEntry *)outRecord)->operator=(reinterpret_cast<const StringPairEntry &>(s_weaponSetOW));
        }
    }
}

// FUNCTION: 0x007C3600
void CCCombatData::SetWeaponSetRecord(const CombatTreeSetRecord &record)
{
    weaponSetRecord.weaponSet = record.weaponSet;
    weaponSetRecord.name = record.name;
    weaponSetRecord.desc = record.desc;
    int id = weaponSetRecord.weaponSet;
    if (id == s_weaponSetWS.styleId || id == s_weaponSetOW.styleId)
    {
        weaponStyle = 1;
        return;
    }
    if (id == s_weaponSetDW.styleId)
    {
        weaponStyle = 2;
        return;
    }
    // Byte-accuracy branchless form of (id == s_weaponSetTW.styleId ? 3 : 0).
    weaponStyle = ((id != s_weaponSetTW.styleId) - 1) & 3;
}

// FUNCTION: 0x007C3680
float CCCombatData::RangedSightOffset(
    SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> *equipment)
{
    float offset = 0.0f;
    if (WeaponsDrawn())
    {
        Equipment *equipped = equipment->Get();
        CCItem *item = equipped->slots.ItemIn(0);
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
void *CCCombatData::ForScript_GetAttackImpactDamageEffect(void *id)
{
    CGameEffect *effect = FindImpactEffect(reinterpret_cast<unsigned int>(id));
    id = effect;
    if (effect != 0)
        impactEffects.RemoveValue(*reinterpret_cast<CGameEffect **>(&id));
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
                delete *static_cast<CGameEffect **>(impactEffects.At(0));
                *static_cast<CGameEffect **>(impactEffects.At(0)) = 0;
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

// The weapon styles' tree and overlay names (the exe builds each with WeaponSetRecord's constructor 0x007C3410).
const WeaponSetRecord CCCombatData::s_weaponSetNone(-1, L"", L"");

const WeaponSetRecord CCCombatData::s_weaponSetOW(0, L"OW.anb", L"OWOverlay.anb");

const WeaponSetRecord CCCombatData::s_weaponSetWS(1, L"WS.anb", L"WSOverlay.anb");

const WeaponSetRecord CCCombatData::s_weaponSetTW(2, L"TW.anb", L"TWOverlay.anb");

const WeaponSetRecord CCCombatData::s_weaponSetDW(3, L"DW.anb", L"DWOverlay.anb");

// The out-of-line ECDynArray members this unit calls (instantiated at the end of the unit).
