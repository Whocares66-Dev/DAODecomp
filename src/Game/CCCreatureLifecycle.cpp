// CCCreature's constructors and destructor, apart from src/Game/CCCreature.cpp: a unit that
// emits CCCreature's vftable puts 0x0069A100 (CCObject's slot 67, a jmp to
// 0x006958D0) under the name CCObject::GetModelObject, which the calls in
// CCCreature.cpp bind to 0x006958D0 itself: one symbol cannot be both.
#include "CCCreature.h"
#include "CClientExoApp.h"
#include "CAmbientDialogManager.h"
#include "VfxManager.h"
#include "SoundManager.h"
#include "CCPlayer.h"
#include "CCParty.h"
#include "AIMaster.h"
#include "ClientAIMaster.h"
#include "CCPlaceable.h"
#include "CCModule.h"
#include "FloatyLayer.h"
#include "FormPackage.h"
#include "PortraitProperties.h"
#include "CCCreatureStats.h"
#include "PartyTactics.h"
#include "Equipment.h"
#include "Inventory.h"
#include "CAppearance.h"
#include "CCCombatData.h"
#include "PortraitRenderer.h"
#include "PlayerSteering.h"
#include "LookAt.h"
#include "SubActionProgress.h"
#include "SoundEventInstance.h"
#include "TlkString.h"

template <> void std::vector<void *>::_Tidy() throw();
template <> void std::vector<unsigned int>::_Tidy() throw();
template <> void ECBase::ECDynArray<unsigned int>::RemoveValue(const unsigned int &value);

template <class T, template <class> class L> static __forceinline void DeleteAttribute(SmartData::Attribute<T *, L> &a)
{
    if (a.Get())
    {
        delete a.Get();
        a.Set(0);
    }
}

static __forceinline void RemoveNamedMember(SmartData::IAttribute *self, const ECBase::ECString &name)
{
    self->RemoveMember(self->GetMemberId(const_cast<ECBase::ECString *>(&name)));
}

// the object type the creature constructors pass to CCObject
extern unsigned char DAT_00B593FC;

// LockedQueue uses the 8-byte pool specialization. Keeping its destructor here
// lets the checker resolve the destructor call from CCCreature's lifecycle code.
template <> void ChunkPool<8>::ReleaseAll();
// FUNCTION: 0x006AF790
template <> inline __declspec(noinline) ChunkPool<8>::~ChunkPool()
{
    ReleaseAll();
    unsigned int i = 0;
    if (chunks.size() > 0)
    {
        do
        {
            ::operator delete(chunks[i]);
            ++i;
        } while (i < chunks.size());
    }
}

// From src/Game/0x006B0F10_CCCreatureMember9A4_CCCreatureMember9A4.cpp (the
// library's CCCreatureMember9A4 is CCCreature::SoundSetData, the member at
// +0x9A4)
// FUNCTION: 0x006B0F10
CCCreature::SoundSetData::~SoundSetData()
{
}

// From src/Game/0x006B9ED0_CCCreature_CCCreature.cpp

// FUNCTION: 0x006B9ED0
CCCreature::CCCreature(int id, int a, int b)
    : CCObject(DAT_00B593FC, id), isCreature(true), tag(ECBase::ECString()), description(TlkString(0)), rank(0),
      portrait(ECBase::ECString()), isHostile(false), isInParty(false), isDeadAttribute(false), combatTarget(0),
      attributes(ECBase::ECDynArray<CCreatureAttribute *>(0)), classRanks(ECBase::ECDynArray<ClassRank *>(0)),
      heroicStats(ECBase::ECDynArray<CCreatureAttribute *>(0)),
      heroicPartyStats(ECBase::ECDynArray<CCreatureAttribute *>(0)), portraitProperties(0), floatyType(0),
      effectList(ECBase::ECDynArray<EffectGUIInfo *>(0)), paralyzed(false), poisoned(false), canChangeEquipment(true),
      isSummonedCreature(false), summonedCreatureId(0xFFFFFFFF), inCombatAttribute(false), equipmentLayout(0),
      canSwitchWeaponSets(true), currentAction(LocString()), currentActionIcon(ECBase::ECString()),
      pendingAction(LocString()), pendingActionIcon(ECBase::ECString()),
      minimizedSkillHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)),
      minimizedTalentHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)), syncAlign(this),
      abilityUpkeepCost(0.0f), lookAt(0), lookAtEnabled(true), physicsController(0), snappingToGround(false),
      controllerInteractionCount(1), controllerRadius(-1.0f), controllerHeight(-1.0f), controllerCenterY(0.0f),
      slopeSlideSpeed(0.0f), portraitRenderer(0), bodyBagId(0xFFFFFFFF), corpseDecayStarted(false),
      unk7A0(0.0f, 0.0f, 0.0f), modelBuildAllowed(true), stats(0), handItemStealthDirty(0), controllable(true),
      field_0x7FC(0), lockedQueue(32), field_0x850(0), unk940(0), unk944(0), walkRunBlend(0.0f), soundMovementState(3),
      unk964(0), unk968(true), unk969(false), soundSetData(Resources()), vel9F0(0.0f, 0.0f, 0.0f),
      selectionVfxHandle(-1), selectionVfxRow(0), cursorTargeted(0), pooledVfxHandle(-1),
      areaSlotPosition(0.0f, 0.0f, 0.0f), bodyTiltA(0.0f), bodyTiltB(0.0f), bodyTiltRateA(0.0f), bodyTiltRateB(0.0f),
      placementDirty(0), applyAtOnce(0), lightSubsetIndex(-1), userSelected(false), canLevelUp(false), trackable(1),
      ownedAreasOfEffect(0), triggerSet(0), unkBC0(0), equipment(0), inventory(0), tactics(0), perceivedIds(0),
      pendingHostilityChanged(0), stealthCheckCountdown(0), stealthCheckDue(false), unkC40(), statsFloaty(0),
      interactionFloaty(0), offscreenIndicatorFloaty(0), itemConditionResult(0), ambientAccumulatorMs(0.0f),
      decayTime(0), decayDelaySet(false), ghost(0), isStatue(false), inPartyByte(false), heartbeatPeriod(0.0f),
      heartbeatTimer(0.0f), temporaryAnimationTrees(0), equippableSlotMask(0xFFFFFFFF), showAsAllyOnMap(false),
      equippedItemsScaled(false), roamCenter(0.0f, 0.0f, 0.0f), roamDistance(0.0f), roamReturnPending(false),
      roamCheckTimer(0), field_0xCF4(0), importance(0), modelOnScreen(false), timeSinceFullUpdate(0.0f),
      mapIconPosition(0.0f, 0.0f, 0.0f)
{
    InitMembers();
}

// From src/Game/0x006BA890_CCCreature_CCCreature_Clone.cpp
// FUNCTION: 0x006BA890
CCCreature::CCCreature(const CCCreature &other)
    : CCObject(DAT_00B593FC, -1), isCreature(false), tag(ECBase::ECString()), description(LocString()), rank(0),
      portrait(ECBase::ECString()), isHostile(false), isInParty(false), isDeadAttribute(false), combatTarget(0),
      attributes(ECBase::ECDynArray<CCreatureAttribute *>(0)), classRanks(ECBase::ECDynArray<ClassRank *>(0)),
      heroicStats(ECBase::ECDynArray<CCreatureAttribute *>(0)),
      heroicPartyStats(ECBase::ECDynArray<CCreatureAttribute *>(0)), portraitProperties(0), floatyType(0),
      effectList(ECBase::ECDynArray<EffectGUIInfo *>(0)), paralyzed(false), poisoned(false), canChangeEquipment(false),
      isSummonedCreature(false), summonedCreatureId(0), inCombatAttribute(false), equipmentLayout(0),
      canSwitchWeaponSets(false), currentAction(LocString()), currentActionIcon(ECBase::ECString()),
      pendingAction(LocString()), pendingActionIcon(ECBase::ECString()),
      minimizedSkillHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)),
      minimizedTalentHeaders(ECBase::ECDynArray<SmartData::Attribute<short> >(0)), syncAlign(this),
      abilityUpkeepCost(0.0f), bodyBagId(~0u), unk7A0(0.0f, 0.0f, 0.0f), stats(0), field_0x7FC(0), lockedQueue(32),
      field_0x850(0), soundSetData(Resources()), vel9F0(0.0f, 0.0f, 0.0f), areaSlotPosition(0.0f, 0.0f, 0.0f),
      bodyTiltA(0.0f), bodyTiltB(0.0f), bodyTiltRateA(0.0f), bodyTiltRateB(0.0f), placementDirty(false),
      applyAtOnce(false), creaturePoolRef(), userSelected(false), canLevelUp(false), ownedAreasOfEffect(0),
      triggerSet(0), unkBC0(0), equipment(0), inventory(0), tactics(0), perceivedIds(0), pendingHostilityChanged(0),
      unkC40(0), interaction(), temporaryAnimationTrees(0), showAsAllyOnMap(false), roamCenter(0.0f, 0.0f, 0.0f),
      mapIconPosition(0.0f, 0.0f, 0.0f)
{
}

// FUNCTION: 0x006BAFE0
CCCreature::~CCCreature()
{
    attributes.GetValueAddress()->DestroyAll(false);
    classRanks.GetValueAddress()->DestroyAll(false);
    heroicStats.GetValueAddress()->DestroyAll(false);
    heroicPartyStats.GetValueAddress()->DestroyAll(false);
    effectList.GetValueAddress()->DestroyAll(false);
    DeleteAttribute(portraitProperties);
    SetSelectionVfx(0, false);
    unsigned int id = CGameObject_data.Get();
    CAmbientDialogManager::Get()->Clear(id, false, 1);
    CCPlayer *player = g_clientExoApp->player;
    if (player && player->party)
    {
        CCParty *party = player->party;
        party->Remove(CGameObject_data.Get(), true);
        party->RemoveFromPartyPool(CGameObject_data.Get(), true);
    }
    if (CCObject::GetArea())
    {
        RemoveFromArea();
    }
    unsigned int corpseId = CGameObject_data.Get();
    s_pendingCorpseIds.RemoveValue(corpseId);
    if (bodyBagId != ~0u)
    {
        CCPlaceable *bag = g_clientExoApp->GetPlaceableById(bodyBagId);
        if (bag && bag->isBodyBag)
        {
            bag->RemoveFromArea();
            delete bag;
        }
    }
    if (appearance)
    {
        delete appearance;
        appearance = 0;
    }
    if (appearanceSnapshot)
    {
        delete appearanceSnapshot;
        appearanceSnapshot = 0;
    }
    DeleteAttribute(stats);
    AIMaster *ai = g_clientExoApp->aiMaster;
    if (ai)
    {
        ai->ClearAILevel(this);
    }
    CCModule *module = g_clientExoApp->GetModule();
    if (module)
    {
        module->RemoveNamedSlot(&tagText, CGameObject_data.Get());
    }
    DeleteAttribute(equipment);
    DeleteAttribute(inventory);
    if (combatData)
    {
        delete combatData;
        combatData = 0;
    }
    DeleteAttribute(tactics);
    if (portraitRenderer)
    {
        delete portraitRenderer;
        portraitRenderer = 0;
    }
    CCObject::SetPlotGiver(false);
    DestroyPhysicsController();
    if (playerSteering)
    {
        delete playerSteering;
        playerSteering = 0;
    }
    if (lookAt)
    {
        delete lookAt;
        lookAt = 0;
    }
    ReleaseAnimationState();
    unsigned int objectId = CGameObject_data.Get();
    VfxManager::Get()->RemoveEffectsOfObject(objectId, false);
    delete subActionProgress;
    if (g_clientExoApp)
    {
        ClientAIMaster *clientAi = g_clientExoApp->clientAIMaster;
        if (clientAi)
        {
            clientAi->UnregisterObject(this);
        }
    }
    soundEmitter.StopAllInstances();
    soundEmitter2.StopAllInstances();
    if (soundSetName.size())
    {
        SoundManager::Get()->UnloadProject(&soundSetName, 0);
    }
    if (field_0x948)
    {
        delete field_0x948;
        field_0x948 = 0;
    }
    if (field_0x94C)
    {
        delete field_0x94C;
        field_0x94C = 0;
    }
    if (field_0x95C)
    {
        delete field_0x95C;
        field_0x95C = 0;
    }
    if (field_0x960)
    {
        delete field_0x960;
        field_0x960 = 0;
    }
    RemoveNamedMember(this, L"ActionProgress");
    if (interactionFloaty)
    {
        FloatyLayer::Get()->RemoveFloaty(interactionFloaty);
        interactionFloaty = 0;
    }
    FormPackage::ReleaseForCreatureTemplate(this);
}

// The compiler emits this covariant return adjuster for SmartData::SmartObject::Clone.
// FUNCTION: 0x006BD4A0 CCCreature::Clone
