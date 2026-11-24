#pragma once
// CCCreature: RTTI bases CCObject (+0) and ItemPossessor (+0x440, its own 9-slot vftable 0x00B10334);
// sizeof 0xD20 (structs.csv: operator new(0xD20) at 0x0069D9B8, constructor 0x006B9ED0).
// Own members are declared at their structs.csv offsets as matched functions need them; the rest is padding.
#include "CCObject.h"
#include "ItemPossessor.h"
#include "ECBase/ECDynArray.h"
#include "MovementController.h"
#include "AttackRecordList.h"

class MovementPath;
struct MovementUpdate;
namespace Physics { class PhysicsControllerCapsule; }

class ClassRank;
class AcquireItemMessage;
class AcquireAllItemsMessage;

class DisplayFloatyMessage;
class DropItemMessage;
class EquipItemMessage;
class HideAbilityHeaderMessage;
class PlaySoundSetEntryMessage;
class SetQuickslotMessage;
class SetSoundSetMessage;
class ShowAbilityHeaderMessage;
class SwitchWeaponSetMessage;
class SwitchWeaponSetNowMessage;
class UnequipItemMessage;
class CCCreature : public CCObject, public ItemPossessor {
public:
    // The exe's overloaded name for the message handlers (the template arguments of the handler RTTI carry it);
    // the bodies are the HandleMessage_<Message> functions below.
    bool HandleMessage(const AcquireAllItemsMessage& message);
    bool HandleMessage(const AcquireItemMessage& message);
    bool HandleMessage(const DisplayFloatyMessage& message);
    bool HandleMessage(const DropItemMessage& message);
    bool HandleMessage(const EquipItemMessage& message);
    bool HandleMessage(const HideAbilityHeaderMessage& message);
    bool HandleMessage(const PlaySoundSetEntryMessage& message);
    bool HandleMessage(const SetQuickslotMessage& message);
    bool HandleMessage(const SetSoundSetMessage& message);
    bool HandleMessage(const ShowAbilityHeaderMessage& message);
    bool HandleMessage(const SwitchWeaponSetMessage& message);
    bool HandleMessage(const SwitchWeaponSetNowMessage& message);
    bool HandleMessage(const UnequipItemMessage& message);
    // own slots after CCObject's 112 (CCCreature's table 0x00B10484); signatures not read unless used
    virtual void SetTag();                  // slot 112, 0x006A2170
    virtual void vf1C4();                   // slot 113, Stub::ReturnThis
    virtual void vf1C8();                   // slot 114, Stub::ReturnZero_8
    virtual void ReleaseAnimationState();   // slot 115, 0x006A06B0
    virtual int IsDead();                   // slot 116, 0x006A3660

    bool HandleMessage_AcquireItemMessage(AcquireItemMessage* msg);  // 0x006A70E0
    unsigned char HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMessage* msg);  // 0x006A1FD0
    int ForScript_GetClassRank(int classId);
    MovementPath* Movement();                 // 0x006A2570
    void PlaceObstacle();                     // 0x006A3BC0
    bool ControllerOverlaps(void* position);  // 0x006B1600
    void SnapToGround(bool skipOverlapTest);  // 0x006B1790
    void DropWalk();                          // 0x006A2A20
    bool IsControlled();                      // 0x006A7D30
    void UpdateController(float dt, MovementUpdate* update);
    void UpdateMovement(float dt);            // 0x006BB890
    CastRecord* GetCastRecord();              // 0x006A0180

    char pad_0444[0x544 - 0x444];
    SmartData::Attribute<ECBase::ECDynArray<ClassRank*>, SmartData::IndexedMemberLookup> classRanks;  // +0x544
    char pad_0560[0x770 - 0x560];
    Physics::PhysicsControllerCapsule* physicsController;  // +0x770
    bool snappingToGround;                  // +0x774
    char pad_775[0x778 - 0x775];
    int controllerInteractionCount;         // +0x778
    float controllerRadius;                 // +0x77C
    float controllerHeight;                 // +0x780
    float controllerCenterY;                // +0x784
    char pad_788[0xA30 - 0x788];
    MovementController movementController;  // +0xA30
    char pad_B30[0xB54 - 0xB30];
    AttackRecordList attackRecords;         // +0xB54 (GetCastRecord 0x006A0180: ecx = this + 0xB54)
    char pad_B60[0xC90 - 0xB60];
    int ghost;                              // +0xC90
    char pad_C94[0xD20 - 0xC94];            // own members (structs.csv), not yet declared
};

typedef char CCCreature_ItemPossessor_at_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];
typedef char CCCreature_physicsController_at_0x770[offsetof(CCCreature, physicsController) == 0x770 ? 1 : -1];
typedef char CCCreature_movementController_at_0xA30[offsetof(CCCreature, movementController) == 0xA30 ? 1 : -1];
typedef char CCCreature_attackRecords_at_0xB54[offsetof(CCCreature, attackRecords) == 0xB54 ? 1 : -1];
typedef char CCCreature_ghost_at_0xC90[offsetof(CCCreature, ghost) == 0xC90 ? 1 : -1];
typedef char CCCreature_size_0xD20[sizeof(CCCreature) == 0xD20 ? 1 : -1];
