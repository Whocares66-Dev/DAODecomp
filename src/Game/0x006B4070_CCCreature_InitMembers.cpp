#include "CCCreature.h"
#include "CClientExoApp.h"
#include "PlayerSteering.h"
#include "CAppearance.h"
#include "SoundEventInstance.h"
#include "CCCreatureStats.h"
#include "CCreatureAttribute.h"
#include "Equipment.h"
#include "Inventory.h"
#include "CCCombatData.h"
#include "PortraitProperties.h"
#include "SubActionProgress.h"
#include "MovementPath.h"
#include "CreatureProperties.h"
#include "NoWinClassMacros.h"
#include <xmmintrin.h>
#include <intrin.h>
#pragma intrinsic(_ReadWriteBarrier)

template <>
std::vector<CCreatureAttribute *>::iterator std::vector<CCreatureAttribute *>::insert(iterator where,
                                                                                      CCreatureAttribute *const &value);

static __forceinline void PushCreatureAttribute(ECBase::ECDynArray<CCreatureAttribute *> *a, CCreatureAttribute *value)
{
    unsigned int n = a->InlineSize();
    if (n < a->capacity())
    {
        CCreatureAttribute **p = a->RawLast();
        *p = value;
        a->RawLastRef() = p + 1;
    }
    else
    {
        a->insert(a->end(), value);
    }
}

static __forceinline void InitMovementWorld(MovementController &mc, Pathfinding::World *world)
{
    MovementPath *&current = mc.path;
    MovementPath *primary = mc.primaryPath;
    primary->world = world;
    current = mc.primaryPath;
}

struct Vec4Assign
{
    __m128 v;
    __forceinline Vec4Assign &operator=(const Math::Vector4f &other)
    {
        v = other.v;
        return *this;
    }
};

static __forceinline void AddActionProgressMember(SmartData::IAttribute *self, const ECBase::ECString &name,
                                                  SubActionProgress *value)
{
    unsigned int key = Crc32Wide(name.c_str(), static_cast<int>(name.size()));
    self->AddMember(key, &value->progress);
    self->SetMemberName(const_cast<ECBase::ECString *>(&name), key);
}

static __forceinline unsigned int InventoryOwnerId(CCCreature *self)
{
    unsigned int result = self->CGameObject_data.Get();
    _ReadWriteBarrier();
    return result;
}

// FUNCTION: 0x006B4070
void CCCreature::InitMembers()
{
    RegisterClass();
    playerSteering = new PlayerSteering(this);
    appearance = new CAppearance;
    appearanceSnapshot = 0;
    pendingAppearance = 0;
    placed = 1;
    subActionProgress = 0;
    surfaceSoundRow = 0;
    unkB6D = 0;
    userSelected.Set(false);
    seenByParty = 0;
    isPlotGiver = 0;
    canLevelUp.Set(false);
    unk7D8 = 200000;
    unk7DC = 0;
    unk7E4 = 0;
    package = 0;
    packageAI = 0;
    charType = 255;
    stealthMode = 0;
    field_0x948 = new SoundEventInstance;
    field_0x94C = new SoundEventInstance;
    field_0x960 = new SoundEventInstance;
    field_0x95C = new SoundEventInstance;
    soundEmitter.AttachInstance(field_0x948);
    soundEmitter.AttachInstance(field_0x94C);
    soundEmitter.AttachInstance(field_0x95C);
    soundEmitter.AttachInstance(field_0x960);
    Math::Vector4f zero;
    zero.x = 0.0;
    mainHandSoundMaterial = -1;
    zero.y = 0.0;
    offHandSoundMaterial = -1;
    zero.z = 0.0;
    soundMovementState = 0;
    reinterpret_cast<Vec4Assign &>(vel9F0) = zero;
    vegetationSoundDistance = 1.0f;
    updateTimer = 0.0f;
    stats.Set(new CCCreatureStats(this));
    unsigned int i = 0;
    if (CreatureProperties::s_defaultPropertyCount > 0)
    {
        ECBase::ECDynArray<CCreatureAttribute *> *a = attributes.GetValueAddress();
        do
        {
            PushCreatureAttribute(a, new CCreatureAttribute);
            ++i;
        } while (i < CreatureProperties::s_defaultPropertyCount);
    }
    equipment.Set(new Equipment(this));
    inventory.Set(new Inventory(InventoryOwnerId(this), 9, 12));
    combatData = new CCCombatData;
    treasureCategory = 0;
    combatantType = 0;
    unkC10 = 0;
    unkC14 = 0;
    canDiePermanently = 0;
    if (g_clientExoApp)
    {
        Pathfinding::World *world = g_clientExoApp->pathfindingWorld;
        _ReadWriteBarrier();
        InitMovementWorld(movementController, world);
    }
    stealthRadius = 3.0f;
    playerId = -1;
    charType = 0;
    stealthMode = 0;
    unkC50 = 0;
    spawnEventSent = 0;
    unkC5C = 255;
    loading = 0;
    {
        DefaultSet<int> empty(-1);
        perceivedIds = empty;
    }
    SetCombatState(0);
    if (g_clientExoApp)
    {
        OnPositionChanged(&position, 0);
        OnOrientationChanged();
    }
    approachTimerActive = false;
    approachTimer = 0;
    portraitProperties.Set(new PortraitProperties);
    effectsDirty = true;
    abilityUpkeepCost.Set(0.0f);
    AddNamedMember(L"IsCreature", &isCreature);
    AddNamedMember(L"Description", &description);
    AddNamedMember(L"Rank", &rank);
    AddNamedMember(L"Portrait", &portrait);
    AddNamedMember(L"PortraitProperties", &portraitProperties);
    AddNamedMember(L"IsHostile", &isHostile);
    AddNamedMember(L"IsInParty", &isInParty);
    AddNamedMember(L"IsDead", &isDeadAttribute);
    AddNamedMember(L"Attributes", &attributes);
    AddNamedMember(L"ClassRanks", &classRanks);
    AddNamedMember(L"HeroicStats", &heroicStats);
    AddNamedMember(L"HeroicPartyStats", &heroicPartyStats);
    AddNamedMember(L"FloatyType", &floatyType);
    AddNamedMember(L"CombatTarget", &combatTarget);
    AddNamedMember(L"EffectList", &effectList);
    AddNamedMember(L"Paralyzed", &paralyzed);
    AddNamedMember(L"Poisoned", &poisoned);
    AddNamedMember(L"CanChangeEquipment", &canChangeEquipment);
    AddNamedMember(L"IsSummonedCreature", &isSummonedCreature);
    AddNamedMember(L"SummonedCreatureID", &summonedCreatureId);
    AddNamedMember(L"Stats", &stats);
    AddNamedMember(L"Equipment", &equipment);
    AddNamedMember(L"ActiveWeaponSet", &equipment.Get()->activeWeaponSet);
    AddActionProgressMember(this, L"ActionProgress", GetOrCreateSubActionProgress());
    AddNamedMember(L"Tactics", &tactics);
    AddNamedMember(L"UserSelected", &userSelected);
    AddNamedMember(L"CanLevelUp", &canLevelUp);
    AddNamedMember(L"PortraitLevelUp", &canLevelUp);
    AddNamedMember(L"InCombat", &inCombatAttribute);
    AddNamedMember(L"EquipmentLayout", &equipmentLayout);
    AddNamedMember(L"CanSwitchWeaponSets", &canSwitchWeaponSets);
    AddNamedMember(L"CurrentAction", &currentAction);
    AddNamedMember(L"CurrentActionIcon", &currentActionIcon);
    AddNamedMember(L"PendingAction", &pendingAction);
    AddNamedMember(L"PendingActionIcon", &pendingActionIcon);
    AddNamedMember(L"ShowAsAllyOnMap", &showAsAllyOnMap);
    AddNamedMember(L"MinimizedSkillHeaders", &minimizedSkillHeaders);
    AddNamedMember(L"MinimizedTalentHeaders", &minimizedTalentHeaders);
    AddNamedMember(L"AbilityUpkeepCost", &abilityUpkeepCost);
    vf68();
}
