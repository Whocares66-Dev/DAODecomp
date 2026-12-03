#include "CCObject.h"

// The Tag attribute's copy (the call goes to 0x007510E0, folded with its value
// constructor) does not throw: no unwinding state is kept around it.
template <>
SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                     SmartData::ObserverNotification>::Attribute(const Attribute &) throw();

// The copy constructor copies only x, y and z of its Vector4f members (never w),
// each in member order: done in place in the following member's initializer.
static __forceinline void CopyXYZ(Math::Vector4f &dst, const Math::Vector4f &src)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

// The script variable buckets are copied through the element copy constructor
// (eh vector copy constructor iterator), out of line here.
// FUNCTION: 0x0068A3C0 ECBase::ECDynArray<ScriptVariable>::ECDynArray

// FUNCTION: 0x007515D0
CCObject::CCObject(const CCObject &o)
    : CGameObject(o), SmartData::SmartObject(o), SEffectsHolder(o), tagAttribute(o.tagAttribute),
      worldPositionX(o.worldPositionX), worldPositionY(o.worldPositionY), worldOrientationY(o.worldOrientationY),
      tagText(o.tagText), nameAttribute(o.nameAttribute), attachedIds(o.attachedIds), attachedToId(o.attachedToId),
      placementRotation((CopyXYZ(position, o.position), CopyXYZ(orientation, o.orientation), o.placementRotation)),
      roomId(o.roomId), animBase(o.animBase), effectList(o.effectList), projectileQueue(o.projectileQueue),
      reserved160(o.reserved160), visualStateLocked(o.visualStateLocked),
      animationRequestsOnce(o.animationRequestsOnce), animationRequestsLooping(o.animationRequestsLooping),
      reserved188(o.reserved188), visibilityState(o.visibilityState), visibilityTarget(o.visibilityTarget),
      fadeValue(o.fadeValue), appliedFadeValue(o.appliedFadeValue), fadeScale(o.fadeScale),
      appliedFadeScale(o.appliedFadeScale), reserved1A0(o.reserved1A0), fadeFlag(o.fadeFlag),
      appliedFadeFlag(o.appliedFadeFlag), reserved1A8(o.reserved1A8), visible(o.visible),
      groundHeight((CopyXYZ(groundVector, o.groundVector), o.groundHeight)), groundCacheValid(o.groundCacheValid),
      visibilityLock(o.visibilityLock), wsA(o.wsA), wsB(o.wsB), wsC(o.wsC), wsD(o.wsD), shownInRoom(o.shownInRoom),
      notHeldByCutscene(o.notHeldByCutscene), sceneControlled(o.sceneControlled), lodClass(o.lodClass),
      lodCost(o.lodCost), reserved248(o.reserved248), reserved24C(o.reserved24C), unusedFlag250(o.unusedFlag250),
      areaId(o.areaId), animBaseCreated(o.animBaseCreated), isPlotDestination(o.isPlotDestination),
      isPlotGiver(o.isPlotGiver), mapNoteVisibleAttribute(o.mapNoteVisibleAttribute),
      eventScriptName(o.eventScriptName), eventScriptSet(o.eventScriptSet), disabledEvents(o.disabledEvents),
      eventListeners(o.eventListeners), currentScriptEvent(o.currentScriptEvent), redirectedEvent(o.redirectedEvent),
      aiLevel(o.aiLevel), aiLevelLock(o.aiLevelLock), objectTimer(o.objectTimer), destroyable(o.destroyable),
      destroyRequested(o.destroyRequested), immortal(o.immortal), plot(o.plot), active(o.active),
      alwaysVisible(o.alwaysVisible), previousCommand(o.previousCommand), commandQueue(o.commandQueue),
      currentActionQueue(o.currentActionQueue), scriptVariables(o.scriptVariables),
      lastHostileActor(o.lastHostileActor), reactionOverrideSet(o.reactionOverrideSet),
      reactionOverrideValue(o.reactionOverrideValue), groupId(o.groupId), teamId(o.teamId),
      originalTeamId(o.originalTeamId), interactionRadius(o.interactionRadius), animPlayFlag(o.animPlayFlag),
      commandResult(o.commandResult), resRef(o.resRef), room(o.room), manualPlacement(o.manualPlacement),
      deactivationPending(o.deactivationPending), savedUnavailableLodLevels(o.savedUnavailableLodLevels),
      savedModelLodLevel(o.savedModelLodLevel), interactive(o.interactive), highlighted(o.highlighted),
      areaTargetHighlight(o.areaTargetHighlight), mouseOver(o.mouseOver), dragSelectHighlight(o.dragSelectHighlight),
      registeredInWorld(o.registeredInWorld)
{
}
