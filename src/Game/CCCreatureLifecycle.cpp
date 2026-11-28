// CCCreature's constructors, apart from src/Game/CCCreature.cpp: a unit that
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

// the object type the creature constructors pass to CCObject
extern unsigned char DAT_00B593FC;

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

// The compiler emits this covariant return adjuster for SmartData::SmartObject::Clone.
// FUNCTION: 0x006BD4A0 CCCreature::Clone
