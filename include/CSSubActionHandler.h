#pragma once
// CSSubActionHandler: the server's sub-action executor (operator new(0xC8) in
// AIMaster::AIMaster 0x0064B3AE, constructor 0x007AB830). Initialize 0x007AB8D0
// builds two handler tables: 54 pointers indexed by sub-action type (handlers)
// and 43 indexed by command type (commandSteps); each handler is a member
// taking the sub-action and the owner object.
#include "CSubActionController.h"
#include "SubActionPool.h"
#include "CombatAnimPicker.h"
#include "ECBase/ECDynArray.h"
#include <stddef.h>
struct EffectBuf;
class AnimationPlacement;

class CCObject;
class CGameObject;
class CCCreature;
class CCArea;
class CDataArrays;
class CGameEffect;
class MovementController;
class SubActionProgress;
struct Vector3;
class SubAction;
namespace Math
{
class Vector4f;
}

class __single_inheritance CSSubActionHandler;

class CSSubActionHandler : public CSubActionController
{
  public:
    typedef int (CSSubActionHandler::*ActionHandler)(SubAction *, CCObject *);
    enum ProgressType
    {
        ProgressType_None = 0
    };

    CSSubActionHandler();                                   // 0x007AB830
    virtual ~CSSubActionHandler();                          // slot 0, 0x007AB8B0 (body 0x007AAB60)
    virtual void Initialize();                              // slot 1, 0x007AB8D0
    virtual int Execute(CCObject *owner, SubAction *subAction); // slot 2, 0x007A7300

    // sub-action builders and the remaining time: thiscalls that never read this
    int RemainingMs(SubAction *action); // 0x007A1AE0
    int AddMoveToLocationSubAction(CCObject *object, Math::Vector4f *position, unsigned char flag, float value, int a,
                                   int b); // 0x007A1B00
    int AddApproachRangedSubAction(CGameObject *owner, unsigned int targetId, int flag1, float f0, float f1, int unused,
                                   int front); // 0x007A1BD0
    int AddWaitSubAction(CCObject *owner, int delayMs, int front); // 0x007A1CC0
    int AddSubAction41(CCObject *owner, unsigned int targetId, float distance, int value, int front); // 0x007A1D70

    // sub-action type handlers
    int AimWait(SubAction *subAction, CCObject *owner); // 0x007A2410
    int ApplyOrRemoveAnimationTree(SubAction *subAction,
                                   CCObject *owner);              // 0x007A2110
    int ApproachMelee(SubAction *subAction, CCObject *owner);     // 0x007AA560
    int ApproachRanged(SubAction *subAction, CCObject *owner);    // 0x007AA200
    int AttackPendingTurn(SubAction *subAction, CCObject *owner); // 0x007A3440
    int AttackPrepare(SubAction *subAction, CCObject *owner);     // 0x007A6150
    int CommandStep(SubAction *subAction, CCObject *owner);       // 0x007A1E40
    int Conjure(SubAction *subAction, CCObject *owner);           // 0x007A66A0
    int DrawOrSheathe(SubAction *subAction, CCObject *owner);     // 0x007A26E0
    int Drive(SubAction *subAction, CCObject *owner);             // 0x007A8C20
    int DropItem(SubAction *subAction, CCObject *owner);          // 0x007A67C0
    int Equip(SubAction *subAction, CCObject *owner);             // 0x007A25C0
    int ExecuteEffect(SubAction *subAction, CCObject *owner);     // 0x007AAC10
    int Fly(SubAction *subAction, CCObject *owner);               // 0x007A2B60
    int ForceFollowObject(SubAction *subAction, CCObject *owner); // 0x007A1F10
    int GiveItem(SubAction *subAction, CCObject *owner);          // 0x007A2990
    int HandleAction1D(SubAction *subAction,
                       CCObject *owner); // folded to Stub::ReturnTrue_8
    int HandleAction29(SubAction *subAction,
                       CCObject *owner); // folded to Stub::ReturnTrue_8
    int HandleAction31(SubAction *subAction,
                       CCObject *owner);                             // folded to Stub::ReturnTrue_8
    int InteractWithObject(SubAction *subAction, CCObject *owner);   // 0x007A6EA0
    int JumpToLocation(SubAction *subAction, CCObject *owner);       // 0x007A4100
    int JumpToObject(SubAction *subAction, CCObject *owner);         // 0x007A3C80
    int MoveToLocation(SubAction *subAction, CCObject *owner);       // 0x007A99B0
    int MoveToMultiLocations(SubAction *subAction, CCObject *owner); // 0x007A9BD0
    int PickUpItem(SubAction *subAction, CCObject *owner);           // 0x007A68F0
    int PlayAnimation(SubAction *subAction, CCObject *owner);        // 0x007A4390
    int ShotPending(SubAction *subAction, CCObject *owner);          // 0x007A6490
    int SpeakString(SubAction *subAction, CCObject *owner);          // 0x007A1FC0
    int SpeakStrref(SubAction *subAction, CCObject *owner);          // 0x007A2080
    int StayNearLocation(SubAction *subAction, CCObject *owner);     // 0x007A4AF0
    int StayNearObject(SubAction *subAction, CCObject *owner);       // 0x007A48B0
    int StayNearObjectBand(SubAction *subAction, CCObject *owner);   // 0x007A49E0
    int Swing(SubAction *subAction, CCObject *owner);                // 0x007A87C0
    int SwitchWeaponSet(SubAction *subAction, CCObject *owner);      // 0x007A1ED0
    int TakeItem(SubAction *subAction, CCObject *owner);             // 0x007A2A50
    int Talk(SubAction *subAction, CCObject *owner);                 // 0x007A3700
    int Turn(SubAction *subAction, CCObject *owner);                 // 0x007A6BA0
    int TurnToObject(SubAction *subAction, CCObject *owner);         // 0x007A69E0
    int TurnToPoint(SubAction *subAction, CCObject *owner);          // 0x007A6AF0
    int Unequip(SubAction *subAction, CCObject *owner);              // 0x007A2650
    int UseAbility(SubAction *subAction, CCObject *owner);           // 0x007A7440
    int UseAbilityPending(SubAction *subAction, CCObject *owner);    // 0x007A83F0
    int UseObject(SubAction *subAction, CCObject *owner);            // 0x007A78F0
    int Wait(SubAction *subAction, CCObject *owner);                 // 0x007A20C0
    int WaitForAnimationLength(SubAction *subAction,
                               CCObject *owner); // 0x007A1E70
    bool SetApproachGoal(CCCreature *creature, CDataArrays *arrays,
                         CCArea *area); // 0x007A6CA0
    bool ChooseAwayGoal(CCArea *area, CCCreature *creature, Math::Vector4f *place, float distance,
                        Math::Vector4f *out); // 0x007A5450
    int MoveUpdate(CCCreature *creature, CDataArrays *arrays, float f,
                   int n); // 0x007A9130

    // helpers
    static void __cdecl ApplyAnimationPlacement(CCCreature *creature, int ms,
                                                AnimationPlacement *placement); // 0x007A3370
    bool ApproachGoalMoved(CCCreature *creature, CDataArrays *subAction,
                           MovementController *controller);                                          // 0x007A50F0
    bool ApproachTargetValid(CCObject *target, CCCreature *creature, float distance, int allowDead); // 0x007A59C0
    bool ApproachTimedOut(CCCreature *creature, CDataArrays *data);                                  // 0x007A2210
    void ClampRangeFloats(CDataArrays *data);                                                        // 0x007A2270
    int FilterMoveResult(CCCreature *creature, int result);                                                // 0x007A3190
    static int __cdecl GetInteractionAnimation(unsigned int param1, char param2, int param3, int param4,
                                               int param5); // 0x007A4BC0
    bool HasCreatureAndSubAction(CCCreature *creature,
                                 SubAction *subAction);    // 0x007A2240
    bool HasData(CDataArrays *data, CCCreature *creature); // 0x007A2260
    static void __cdecl KeepWalkerOutOfConversation(CCCreature *__restrict creature,
                                                    float *param); // 0x007A3B90
    bool MoveBlockedByHoldPosition(CCCreature *creature);                // 0x007A2AE0
    Vector3 *PlainApproachGoal(Vector3 *out, CCArea *area, CCCreature *creature, const Vector3 *place, float distance,
                               float minimum); // 0x007A31C0
    int PlayClipOnce(SubAction *subAction, CCObject *creature, int value, int p4, unsigned char p5, unsigned char p6,
                     unsigned char p7); // 0x007A5E80
    static void __cdecl PlayClipTimed(CCCreature *creature, SubAction *subAction, unsigned int value,
                                      AnimationPlacement *out); // 0x007A4D50
    static void __cdecl PlayClipWithPlacement(CCObject *self, int value, bool flag,
                                              void *clipRequest); // 0x007A6C10
    static void __cdecl PlayEffectOneShotPlaced(CCObject *self, SubAction *subAction,
                                                CGameEffect *effect); // 0x007A7290
    void QueueAimFireIfSeen(CCCreature *param_1, CCObject *param_2,
                            float *param_3); // 0x007A4DD0
    static void __cdecl ReactToCreatureInTheWay(CCCreature *creature,
                                                ECBase::ECDynArray<CCCreature *> *list); // 0x007A3A20
    static int __cdecl HandleCreaturesInTheWay(CDataArrays *data, CCCreature *creature, Math::Vector4f *direction,
                                               ECBase::ECDynArray<CCCreature *> *list); // 0x007A3810
    static void __cdecl CreaturesInTheWayInCombat(CCCreature *creature,
                                                  const Math::Vector4f *dir); // 0x007A8FF0
    void SetWeaponState(CCCreature *creature, int mode,
                        unsigned char overlay); // 0x007A4F90
    void StoreProgress(SubActionProgress *progress, SubAction *subAction,
                       int result); // 0x007A3130
    static void SyncEffectPlacement(CCObject *self, CGameEffect *effect,
                                    AnimationPlacement *out); // 0x007A6DA0 (__cdecl)
    static void __cdecl ComputeClipPlacement(CCObject *actor, void *clipRequest,
                                             void *outPlacement); // 0x007A5A30
    int TurnToward(CCObject *owner, CDataArrays *arrays, float *dir, int target,
                   bool flag); // 0x007A51F0

    static float s_flyMaxDistance;
    static float s_blockerProbeStepMax;
    static int s_standingLimitMs;

    ChunkPool<SubAction> pool;                      // +0x04: constructed with count 8; the next member is at +0x48
    ActionHandler *handlers;                        // +0x48: operator new(0xD8) = 54 handler pointers,
                                                    // by sub-action type
    ActionHandler *commandSteps;                    // +0x4C: operator new(0xAC) = 43 pointers, by command type
    ECBase::ECDynArray<ProgressType> progressTypes; // +0x50
    CombatAnimPicker combatAnimPicker;              // +0x60: to the end of the object at 0xC8
};

typedef char CSSubActionHandler_pool_at_0x4[offsetof(CSSubActionHandler, pool) == 0x4 ? 1 : -1];
typedef char CSSubActionHandler_handlers_at_0x48[offsetof(CSSubActionHandler, handlers) == 0x48 ? 1 : -1];
typedef char CSSubActionHandler_progressTypes_at_0x50[offsetof(CSSubActionHandler, progressTypes) == 0x50 ? 1 : -1];
typedef char
    CSSubActionHandler_combatAnimPicker_at_0x60[offsetof(CSSubActionHandler, combatAnimPicker) == 0x60 ? 1 : -1];
typedef char CSSubActionHandler_size_0xC8[sizeof(CSSubActionHandler) == 0xC8 ? 1 : -1];
