#pragma once
#include <stddef.h>
#include "CCObject.h"
#include "SyncAlign.h"
#include "SoundEmitter.h"
#include "MeleeRings.h"
#include "ChunkPool.h"
#include "dao_vc8_intrin.h"
#pragma intrinsic(_ReadWriteBarrier)

// Kept from the previous form: the generic ChunkPool<T>::Grow calls resize(n) with the default value argument
// for this element type (an extra push 0), while the exe calls the one-argument resize. Declared before the
// constructor below, which uses it.
template <> inline __declspec(noinline) bool ChunkPool<ChunkRecord8>::Grow(unsigned int count)
{
    unsigned int n = count > 1 ? count : 1;
    char *chunk = (char *)::operator new(n * sizeof(ChunkRecord8));
    if (chunk == 0)
    {
        return false;
    }
    chunks.push_back((void *)chunk);
    unsigned int used = records.size();
    records.Resize(used + n);
    for (unsigned int i = 0; i < n; ++i, chunk = (char *)chunk + sizeof(ChunkRecord8))
    {
        records[used + i] = (ChunkRecord8 *)chunk;
    }
    return true;
}

// The 8-byte pool constructor is inlined into LockedQueue's constructor (0x006B9CB0); the generic
// constructor in ChunkPool.h stays out of line, as in every other unit.
template <>
__forceinline ChunkPool<ChunkRecord8>::ChunkPool(unsigned int count)
    : chunks(0), records(0), usedCount(0), mutex(false, 0)
{
    if (count > 0)
        Grow(count);
}

#include "Resources.h"
#include "ECBase/ECHashParams.h"
#include "SmartData/IndexedPointerMemberLookup.h"
#include "ItemPossessor.h"
#include "DefaultSet.h"
#include "ECBase/ECDynArray.h"
#include "MovementController.h"
#include "AttackRecordList.h"
#include "CreaturePoolRef.h"
#include "Pathfinding/Vector4f.h"
#include "CCCreatureStats.h"
#include "CCreatureAttribute.h"
#include "ClassRank.h"
#include "EffectGUIInfo.h"
#include "Equipment.h"
#include "Inventory.h"
#include "PartyTactics.h"
#include "PortraitProperties.h"

class MovementPath;
struct MovementUpdate;
namespace Physics
{
class PhysicsControllerCapsule;
}
namespace Physics
{
class PhysicsActor;
}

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

class AbilityMessage;
class AnimBase;
struct AnimEvent;
class CAppearance;
class TintBlock;
class CCCreatureAppearance;
class CastRecord;
class AcquireAllItemsMessage;
class DropItemMessage;
class EquipItemMessage;
class HideAbilityHeaderMessage;
class SetSoundSetMessage;
class ShowAbilityHeaderMessage;
class SwitchWeaponSetMessage;
class SwitchWeaponSetNowMessage;
class UnequipItemMessage;
class CCPlaceable;
class CCreatureAttribute;
class EquipMessage;
class Inventory;
class PortraitProperties;
class ScriptBackend;
class SoundEventInstance;
class SoundSetMessage;
class UnequipMessage;
class LookAt;
class PlayerSteering;
class PortraitRenderer;
class CCCombatData;
class CreaturePool;
class CCParty;
class CCCreatureStats;
class ClassRecord;
class EffectGUIInfo;
class Equipment;
class PartyTactics;
class CCCreature : public CCObject, public ItemPossessor
{
  public:
    // the creature's locked-queue (0x44 bytes, constructor 0x006B9ED0 builds it
    // with the capacity)
    class LockedQueue : public ChunkPool<ChunkRecord8>
    {
      public:
        LockedQueue(unsigned int capacity);
        // no destructor of its own: ~CCCreature 0x006BAFE0 calls ChunkPool<ChunkRecord8>'s
        // 0x006AF790 for the member
    };
    // the creature's sound set: a hash map of the set's entries, its name and the
    // default entry (0x48 bytes)
    typedef ECBase::ECHashParams<ECBase::ECString> SoundSetCompare;
    typedef stdext::hash_map<ECBase::ECString, Resources, SoundSetCompare> SoundSetMap;
    // what ForScript_InteractWithObject 0x006A9390 stores (its a3..a6) and
    // QueueInteractCommand 0x006A3920 passes on, 16 bytes at +0xC74: a class
    // with an inline constructor, both constructors (0x006B9ED0, 0x006BA890)
    // zero it, and 0x006B9ED0 sets its EH state for the array at +0xC40 before
    // the four stores (after +0xC64..+0xC70), as only a class member does
    struct InteractionParams
    {
        __forceinline InteractionParams() : action(0), variant(0), loopCount(0), repeat(false)
        {
        }
        int action;    // +0x0
        int variant;   // +0x4
        int loopCount; // +0x8
        bool repeat;   // +0xC
    };
    class SoundSetData
    {
      public:
        SoundSetData(Resources unused);
        bool InsertName(const ECBase::ECString &name,
                        const void *handle); // 0x006B9BC0
        ~SoundSetData();
        bool Contains(const ECBase::ECString &key); // 0x005066E0: `!empty() && find != end`
        SoundSetMap map;
        ECBase::ECString name;
        Resources res;
    };
    // The exe's overloaded name for the message handlers (the template arguments
    // of the handler RTTI carry it); the bodies are the HandleMessage_<Message>
    // functions below.
    bool HandleMessage(const AcquireAllItemsMessage &message);
    bool HandleMessage(const AcquireItemMessage &message);
    bool HandleMessage(const DisplayFloatyMessage &message);
    bool HandleMessage(const DropItemMessage &message);
    bool HandleMessage(const EquipItemMessage &message);
    bool HandleMessage(const HideAbilityHeaderMessage &message);
    bool HandleMessage(const PlaySoundSetEntryMessage &message);
    bool HandleMessage(const SetQuickslotMessage &message);
    bool HandleMessage(const SetSoundSetMessage &message);
    bool HandleMessage(const ShowAbilityHeaderMessage &message);
    bool HandleMessage(const SwitchWeaponSetMessage &message);
    bool HandleMessage(const SwitchWeaponSetNowMessage &message);
    bool HandleMessage(const UnequipItemMessage &message);
    virtual Messages::ClassInfo *GetClassInfo(); // 0x006BA780
    virtual void RegisterClass();                // 0x006C13E0 (SmartObject's slot)
    void RegisterMessageHandlers();              // 0x006C1310
    CCCreature(int id, int a, int b);            // 0x006B9ED0
    CCCreature(const CCCreature &other);         // 0x006BA890 (Clone 0x006BD3B0 news a copy)
    virtual ~CCCreature();                       // slot 0, 0x006BD4B0
    virtual CCCreature *Clone();                 // covariant: Clone 0x006BD4A0 is the return adjuster (slot 1 of the
                                                 // table at +0x18), the body is 0x006BD3B0 (CloneObject, slot 5)
    virtual CCCreature *GetCreature()
    {
        return this;
    }
    virtual void *GetItemContainer()
    {
        return static_cast<ItemPossessor *>(this);
    }
    virtual void SaveToStruct(void *saveBlock);
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct, unsigned int flags);
    virtual Math::Vector4f *GetStrikePoint(Math::Vector4f *out, int unused);
    virtual void OnPositionChanged(void *position, int flag);
    virtual void OnOrientationChanged();
    virtual bool InMeleeReach(CCCreature *other, Math::Vector4f *param_2);
    virtual int LoadFromStruct(void *saveStruct);
    virtual void RemoveVisualEffects();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim,
                                        int flag);
    virtual float PersonalSpace();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual bool OnAnimationEvent(void *event, bool skip);
    virtual void EventHandler(int event, int a, void *data, int b, int c);
    virtual bool FadeOutFinishedAnimation(void *event);
    virtual void PlayImpactSound(int weaponMaterial, int eventId);
    virtual unsigned char RaiseProjectileLaunched(void *eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
    virtual void ConsumeAmmunition();
    virtual void SetLocation(CCArea *area, void *position, int flag);
    virtual void RemoveFromArea();
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual void MoveTo(float dt, Math::Vector4f *position,
                        RootMotion *rootMotion); // slot 71: ret 0xC (CCObject's Stub::NoOp_12);
                                                 // CCObject::ApplyRootMotion 0x00695A01 passes dt
                                                 // (fld), its position and &anim->rootMotion;
                                                 // CCCreature's 0x006BBB70 compares the position
                                                 // with Vector3::NotEquals
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth();
    virtual void SetMaxHealth(int value);
    virtual void SetShownInRoom(unsigned char on);
    virtual bool GetShownInRoom();
    virtual void SetVisible(bool visible); // slot 79, 0x006AA890 (its matched source takes bool);
                                           // CCObject::SetActive 0x00698D81 pushes 1 / 0
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void UpdateAILevel();
    virtual void RestoreState(); // override slot 86, matched, 0x006A8AC0
    virtual void Update();       // override slot 87, matched, 0x006BE4B0
    virtual void AIUpdate(float dt);
    virtual void ForScript_SetPlot(unsigned char p);
    virtual int IsImmortal(); // 0x006A3750: returns 1/0 in eax (mov eax,1 / xor eax,eax)
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress *GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual bool IsPickable();
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual void UpdateInteractionMarker(bool force,
                                         bool highlightHeld); // slot 106: a bool (SetVisible 0x0069AAA7 stores
                                                              // Input::IsDown's al in a byte and pushes the dword
                                                              // unextended)
    virtual void SetHighlighted(bool value);
    virtual float GetHeight(bool a);
    virtual void SetMouseOver(int value); // 0x0069FFF0: loads the dword argument and passes it
                                          // on to the bag's slot unchanged
    virtual void SetGlow(int param_1);
    virtual void AppendModelObjects(
        std::vector<GraphicsStructures::Object *> *outVector); // slot 111, 0x006B7330 (CCObject's 0x0069A920 pushes
                                                               // into it with std::vector<GraphicsStructures::Object
                                                               // *>::push_back 0x0049D170)
    virtual void SetTag(void *tag);                            // new slot 112, 0x006A2170 (ret 4: passes its
                                                               // argument on to CCObject::SetTag 0x00696590)
    virtual CCCreature *vf1C4()
    {
        return this;
    }
    virtual int vf1C8(int, int)
    {
        return 0;
    }
    virtual void ReleaseAnimationState();
    virtual int IsDead();
    virtual int LoadTemplate(void *resref, bool flag,
                             void *tag);   // new slot 117, matched, 0x006A27B0
    virtual void OnCreated(int gffStruct); // new slot 118, matched, 0x006C2010
    virtual void MarkEffectsDirty();
    virtual unsigned int GetDefaultEffectFlags(); // SEffectsHolder override slot 3, 0x006A9000
    virtual void SEffectsHolder_SetControllerInteractionCount(unsigned char count); // 0x006BA790
    virtual void SetAnimationPaused(unsigned char paused);
    virtual void SetMovementSpeedMultiplier(float value);
    virtual void SEffectsHolder_OnSyncEffectApplied(CGameEffect *effect);
    virtual void SEffectsHolder_OnSyncEffectRemoved(void *effect);
    virtual void SEffectsHolder_OnDeath();
    virtual void SEffectsHolder_OnRevive();
    virtual void SEffectsHolder_SetAbilityUpkeepCost(float value);
    // ItemPossessor's slots (table at +0x440, CCCreature::vftable_at_440
    // 0x00B10334)
    virtual void *FindItemByTag(void *tag);                // slot 1, 0x006A2E60
    virtual ItemMove TakeItemsByTag(void *tag, int count); // slot 2, 0x006B3410
    virtual int CountItemsByTag(void *tag);                // slot 3, 0x006A2EA0
    virtual unsigned int GetOwnerId();                     // slot 5 (shared body 0x007EBCF0)
    virtual ItemLocation *GetItemLocation();               // slot 6, 0x006BA800
    virtual void OnItemAdded(void *item);                  // slot 7, 0x006A2EE0
    virtual void OnItemRemoved(void *item);                // slot 8, 0x006A2FA0
    // matched methods not in the vtable listing above (exact signatures)
    void AddAbility(int abilityId, void *sourceObject); // 0x006A8A70
    void AddPerceived(CCCreature *other, bool flag);    // 0x006B3240
    void AddWeaponAnimationTrees(int kind);             // 0x006B8E70
    void AdjustControllerInteractionCount(bool param);  // 0x006A0E30
    int AnimationStepLength(unsigned int animId);       // 0x006957A0
    void ApplyAnimationTree(int kind, ECBase::ECString *name,
                            bool flag);                  // 0x006B5B30
    void ApplyControllerInteraction(unsigned char flag); // 0x0069EB60 (a byte: SetControllerInteractionCount 0x0069EBB0
                                                         // passes its byte argument on unchanged, no setne)
    bool ApplyGoreLevel(CAppearance *appearance);        // 0x006B73C0: calls
                                                         // CAppearance::ForScript_GetCreatureGoreLevel
                                                         // 0x00748520 on its argument;
                                                         // SETCREATUREGORELEVEL 0x0065D650 passes +0x7B0
    static void __cdecl ApplyHeadMorph(CAppearance *appearance,
                                       AnimBase *anim);         // 0x006BD700
    static void ApplyHandItemStealth(void *item);               // 0x006BC360
    void ApplySavedPortraitSettings();                          // 0x006ADA50
    bool ApplySpawnDead();                                      // 0x006BF710
    void ApplyWieldModelTrees(void *item, int kind);            // 0x006B78D0
    bool BuildAttackImpactSoundKey(void *event, void *key);     // 0x006A04A0
    bool BuildEquipSoundKey(void *event, void *key, int right); // 0x0069E970
    bool BuildFootDownSoundKey(void *event, void *key);         // 0x006AAAA0
    bool BuildModel(CAppearance *input, char update, unsigned char rebuild,
                    bool preserve);                               // 0x006BDC70
    bool BuildMovementSoundKey(void *event, void *key);           // 0x0069E7F0
    bool BuildProjectileFireSoundKey(void *event, void *key);     // 0x0069E910
    bool BuildProjectileLoadSoundKey(void *event, void *key);     // 0x0069E8E0
    bool BuildSwishSoundKey(void *event, unsigned int *key);      // 0x0069E940
    bool BuildUnequipSoundKey(void *event, void *key, int right); // 0x0069E9A0
    bool CanBePushedAside();                                      // 0x006A8D10
    bool CanBleed();                                              // 0x006A3A30
    bool CanCorpseDecay();                                        // 0x006A3AD0
    static int s_corpseFadeMs;
    static int s_corpseDecayStepMs;
    static ECBase::ECDynArray<unsigned int> s_pendingCorpseIds;
    bool CanEquipItemInSlot(CCItem *item, int slot,
                            unsigned char *reason); // 0x006AF630
    bool CanLevelUp();                              // 0x006ACBC0
    int CanPerceive(unsigned int id, int flag, CRoom *r,
                    float *pos);                            // 0x006A2BB0
    bool CanPerformPlaceableAction(CCPlaceable *placeable); // 0x006A8860
    void CheckRoamDistance();                               // 0x006A2D30
    void ChooseAmbientIdle();                               // 0x006A26D0
    float ClampReach60(float value);              // 0x0069F330 (caps ranged reach at 60.0f; member never reads this)
    static void ClearHandItemStealth(void *item); // 0x006BC340
    void ClearRootMotionFlags();                  // 0x006A3CD0
    bool ControllerOverlaps(void *position);      // 0x006B1600
    static void __cdecl CopyNeckTintToBody(CAppearance *appearance, AnimBase *anim,
                                           TintBlock *tintBlock); // 0x006B7400
    static ECBase::ECString s_tintMaskColoursParamName;           // 0x00C3549C
    static ECBase::ECString s_coarseSelectionActorName;           // 0x00C354B8
    static const float s_partyRangeSquared;                       // 0x00B0FC58
    void CreateBackpack();                                        // 0x006A29A0
    void CreateCoarseSelectionActor();                            // 0x006A1730
    void CreateMeleeRings();                                      // 0x006AC2A0
    void CreateOffscreenIndicatorFloaty();                        // 0x0069E490
    void CreateStatsFloaty();                                     // 0x0069E4F0
    void DecayCorpse(bool atEnd);                                 // 0x006B98E0
    void DestroyMadeAmmo(int weaponSet);                          // 0x006A5CD0
    void DestroyPhysicsController();                              // 0x0069EDC0
    void DestroyStatsFloaty();                                    // 0x0069E520
    void DestroyTactics();                                        // 0x006A3710
    void DisableControllerCollision();                            // 0x006A0DF0
    void DropWalk();                                              // 0x006A2A20
    void EnableControllerCollision();                             // 0x006A0E10
    void EnsurePartyTactics();                                    // 0x006A9030
    void EnterCombat();                                           // 0x006ABA40
    unsigned char Equip(CCItem *item, int slot, int weaponSet);   // 0x006BC7F0
    bool EventStringHasPlayHit(void *event);                      // 0x0069E720
    Vector3 *EyesLocal(Vector3 *out);                             // 0x006A1BF0
    void FillCastRecordFromEffect(CDataArrays *effect);           // 0x006A3B90
    void *FindAbilityItem(int abilityId, ECBase::ECString *tag,
                          bool allowAny);                      // 0x006A6400
    Physics::PhysicsActor *FindCoarseSelectionActor();         // 0x006A19E0 (returns
                                                               // PhysicsObject::FindActorByName, slot 25, of the
                                                               // model's physics object +0x1BC)
    int FindDeathblowSyncPlacement(CCCreature *target);        // 0x006A3780
    void ForEachHandSlotItem(void(__cdecl *callback)(void *)); // 0x006A0ED0
    void ForScript_AddItemProperty(CCItem *item, int propertyId,
                                   int power);      // 0x006AC9A0
    void ForScript_ScaleEquippedItems(int param_1); // 0x006A88F0
    void ForScript_ClearPerceptionList();           // 0x006B8D20
    // 0x006AE8B0, ret 4: GuiFSCommand::CreatureCanUseItem passes the item and
    // widens al (movzx at 0x0071527D)
    bool ForScript_CanUseItem(CCItem *item);
    void ForScript_EnableWeaponTrail(bool enable); // 0x006A01B0: ENABLEWEAPONTRAIL pushes setne cl unextended
                                                   // (0x0065E47D); the body stores the low byte at +0xB6D
    void ForScript_EndHeartbeat();                 // 0x0069F460
    ECBase::ECDynArray<unsigned int> ForScript_GetPerceivedCreatureList(
        int mode);                                // 0x006B3330: object ids (0x00670D40 passes the result to
                                                  // ScriptArray(const ObjectArray*) 0x00A2E490)
    void ForScript_InitHeartbeat(float interval); // 0x0069F440
    void ForScript_InteractWithObject(int a1, bool a2, int a3, int a4, int a5, bool a6,
                                      bool a7); // 0x006A9390 (a6 is stored to
                                                // interaction.repeat as passed, no normalising)
    unsigned int ForScript_IsConjuring();       // 0x0073C7B0
    bool ForScript_IsHumanoid();                // 0x006A25A0
    void ForScript_LoadItemsFromTemplate(void *resref,
                                         bool param_2); // 0x006C1E30: LOADITEMSFROMTEMPLATE pushes setne cl
                                                        // unextended (0x0065D964); the body tests the low byte
    void ForScript_RemoveItemProperty(CCItem *self,
                                      unsigned int propertyId);   // 0x006B3540
    void ForScript_SetClassRank(int classId, unsigned int rank);  // 0x006B6120
    void ForScript_SetControllable(bool value);                   // 0x006A5F40
    void ForScript_SetSoundSet(void *name, int flag);             // 0x006BD0E0
    void ForScript_SpawnBodyBag(bool flag);                       // 0x006A91E0
    void ForScript_SwitchWeaponSet(unsigned int index);           // 0x006A8FA0
    void ForwardAnimationEventToMovementController(void *event);  // 0x006A05B0
    unsigned char GetAppearanceHasTurnAttacks();                  // 0x006A8AA0 (returns the entry
                                                                  // byte unnormalised)
    float GetAttributeBase(unsigned int index);                   // 0x0071A230
    float GetControllerHeight();                                  // 0x0069EE10
    int GetDeathblowAttackAnimationId();                          // 0x006A9140
    int GetDecayBehaviour();                                      // 0x006A3A80
    unsigned char GetGender();                                    // 0x006A3650
    void GetHandItems(void **mainHand, void **offHand);           // 0x006A2B40
    float GetHandWeaponArmourPenetration(void *target, int hand); // 0x006A87E0
    unsigned int GetHandWeaponSoundMaterial(void *event,
                                            unsigned char *hand); // 0x0069E7B0
    float GetHandWeaponStrengthModifier(int hand);                // 0x006A8770
    int GetKillerDeathAnimation();                                // 0x006BF8A0
    int GetLevel();                                               // 0x00630460
    LookAt *GetLookAt();                                          // 0x0069E9D0
    void *GetMainHandAttackRecord();                              // 0x006A0160
    int GetMinimapFlags();                                        // 0x006A4270
    bool GetMoveToLocationTarget(Math::Vector4f *targetOut);      // 0x006AD9A0 (writes the whole 16-byte vector)
    void *GetOffHandAttackRecord();                               // 0x006A0170
    CCParty *GetParty();                                          // 0x006A2CC0
    int GetRacialType();                                          // 0x006A7D90
    CCCreatureStats *GetStats();                                  // 0x0069FE20
    int GetSummonEffectObject();                                  // 0x006BCE50
    unsigned int GetSurfaceSoundRow();                            // 0x006A0590
    bool GetSwingResults(int *result, int *wieldMask);            // 0x006A40D0
    bool GetSyncTreeName(ECBase::ECString *outName);              // 0x006A51C0
    unsigned int GetVegetationSoundRow();                         // 0x006A05A0
    int GetWeaponBaseDamage(int hand);                            // 0x006A86F0
    float GetWeaponCombatRating(int hand);                        // 0x006A8680
    int GetWeaponStyle();                                         // 0x006A3C30
    void HandleEmptiedBodyBag(bool param);                        // 0x006A93F0
    void HandleEquipAnimationEvent(unsigned int eventId);         // 0x006A64B0
    unsigned char HandleMessage_AcquireAllItemsMessage(AcquireAllItemsMessage *msg); // 0x006A1FD0
    bool HandleMessage_AcquireItemMessage(AcquireItemMessage *msg);                  // 0x006A70E0
    bool HandleMessage_DisplayFloatyMessage(DisplayFloatyMessage *msg);              // 0x006A73E0
    bool HandleMessage_DropItemMessage(unsigned int *msg);                           // 0x006A72E0
    bool HandleMessage_EquipItemMessage(const EquipItemMessage &msg);                // 0x006BE330
    bool HandleMessage_HideAbilityHeaderMessage(int msg);                            // 0x006B75B0
    bool HandleMessage_PlaySoundSetEntryMessage(PlaySoundSetEntryMessage *msg);      // 0x006B7590
    bool HandleMessage_SetQuickslotMessage(SetQuickslotMessage *m);                  // 0x006A74B0
    bool HandleMessage_SetSoundSetMessage(const SetSoundSetMessage &msg);            // 0x006BE480
    bool HandleMessage_ShowAbilityHeaderMessage(AbilityMessage *msg);                // 0x006B0980
    bool HandleMessage_SwitchWeaponSetMessage(void *message);                        // 0x006AB380
    bool HandleMessage_SwitchWeaponSetNowMessage(int unused);                        // 0x006AB3C0
    bool HandleMessage_UnequipItemMessage(const UnequipItemMessage &msg);            // 0x006BC050
    bool HasEquippableSlotMatch(void *item);                                         // 0x0069F110
    bool HasLootableBodyBag();                                                       // 0x006AB100
    bool HasLootableItems();                                                         // 0x006A90D0
    bool HasParalyzeEffect();                                                        // 0x006B9050
    bool HasPoisonEffect();                                                          // 0x006B90E0
    int HasRangedWeapon();                                                           // 0x006A2AD0
    bool HeadTransform(float *out);         // 0x006A1EF0 (out goes to the head node's
                                            // GetWorldTranslation, IAnimatableNode slot 2)
    bool InPartyByte();                     // 0x0069F140
    bool InStrikingReach(CCObject *target); // 0x006A3DC0 (target: its objectType +0x14 is tested
                                            // for 6, then CCObject slot 29 GetStrikePoint;
                                            // CSSubActionHandler::Swing 0x007A87C0 passes its
                                            // CCObject target)
    void InitMembers();                     // 0x006B4070
    bool IsActivePartyMember();             // 0x006A2CE0
    bool IsControlled();                    // 0x006A7D30
    CastRecord *GetCastRecord();            // 0x006A0180
    int ForScript_GetClassRank(int classId);
    int IsHostileTo(int otherId);               // 0x006A2B80
    bool IsInCombat();                          // 0x006A2580
    bool IsInConversation();                    // 0x006A2960
    bool IsInsideTriggerOrAOE(unsigned int id); // 0x006AE2B0
    bool IsPerceivingHostiles();                // 0x006AC230
    unsigned char IsRootMotionLunging();        // 0x006A3CB0
    int IsStealthedHostileTo(int otherId);      // 0x006A44D0
    int IsStillPerceived(unsigned int id, int flag, bool, CCArea *area, CRoom *room, const Math::Vector4f *,
                         unsigned char *stealthed); // 0x006A8D60
    bool IsWithinCombatApproachRange(unsigned int *outId, const Math::Vector4f *tpos,
                                     bool checkFacing);                                          // 0x006A8380
    void JoinPartyInventory(Inventory *partyInventory);                                          // 0x006A8C10
    void LeaveCombat();                                                                          // 0x006ABBF0
    int Load(CResGFF *templateReader, unsigned int *arg2, Gff4::BlockRef *saveStruct, int flag); // 0x006ABDC0
    int LoadAppearance(int a, int b, int c, int d);                                              // 0x006C1E00
    void LoadEquipItemList(CResGFF *gff, unsigned int *gffStruct,
                           bool replaceInventory); // 0x006BCC30
    void LoadEquipmentLayout();                    // 0x006A3EB0
    int LoadTemplateAndFinish(void *resref, void *fields,
                              void *tag); // 0x006A2900
    bool MakeAbilityCastSoundKey(void *eventString,
                                 unsigned int *key); // 0x006A5B00
    void MakeAmmunition(int ammoBaseItem, CCItem *launcher,
                        int weaponSet);           // 0x006A0750
    bool MakeBodyfallSoundKey(unsigned int *key); // 0x006A5AD0
    void MarkPlacementDirty(bool applyAtOnce);    // 0x0069EE60
    void CreatePhysicsController(float a, float b);
    void SetCombatTrees(int on); // 0x006A7F30
    bool MeetsItemPropertyCondition(CCItem *item,
                                    volatile unsigned int propertyIndex);                             // 0x006ACF60
    bool MeetsItemRequirement(CCItem *item, int index);                                               // 0x006ACEB0
    void MoveLootToBag(CCPlaceable *bag);                                                             // 0x006B9620
    void MoveToLocation(Math::Vector4f *point, int run, float distance, int playerIssued, int delay); // 0x006ADF70
    MovementPath *Movement();                                                                         // 0x006A2570
    void OnAnimEventAttackImpact(void *event);                                                        // 0x006A6230
    bool OnHideShowNodeEvent(AnimEvent *event);                                                       // 0x006A05C0
    void OnAnimEventDeathblowDamage(AnimEvent *event);                                                // 0x006A62F0
    bool OnAnimEventDeathblowDieMerge(void *animEvent);                                               // 0x006BFC80
    bool OnAnimEventDecapitateVFX(void *event);                                                       // 0x006A5C10
    bool OnAnimEventWeaponBlocked(void *event);                                                       // 0x006A5B70
    bool PlayAnimationEventSound(void *animEvent);                                                    // 0x006B6290
    bool OnAttachPointEvent(void *event);                                                             // 0x0069E5B0
    void OnAttackImpactReactionEvent(void *event);                                                    // 0x006AB040
    bool OnDeathblowAttackEvent(void *event);                                                         // 0x006AABB0
    bool OnDecapitateEvent(void *event);                                                              // 0x006AAC20
    bool OnEquipAnimationEvent(void *event);                                                          // 0x006AAC00
    void OnGroupChanged(unsigned int oldGroup,
                        unsigned int newGroup);              // 0x006B8250
    void OnHealthChanged(float oldHealth, bool playEffects); // 0x006BC4B0
    void OnItemEquipped(CCItem *item, int slot);             // 0x006C16E0
    void OnItemUnequipped(CCItem *item, int slot);           // 0x006C19F0
    void OnManaStaminaChanged(float oldValue);               // 0x006AFB90
    void OnModelLoaded(int mode);                            // 0x006C04C0
    static void OnModelLoadedCallback(unsigned int creatureId,
                                      int mode);                    // 0x006C13B0
    int PathBlocker();                                              // 0x006A7E10
    int PickPauseTwitchAnimation();                                 // 0x006A01E0 (library name; its body is a
                                                                    // free function: no this)
    bool PlaceInPartyFormation(CCCreature *controlled, float *arg); // 0x006AA440
    void PlaceObstacle();                                           // 0x006A3BC0
    int PlayAttackAnimationRow(int row);                            // 0x006A41A0
    bool PlayMissEvadeReaction(void *event, void *handRecord);      // 0x006AAE20
    bool PlayMovementSoundInstance(SoundEventInstance *inst, void *name,
                                   void **out);                 // 0x006AA940
    void PlaySoundSet(int soundSetId, float volume, bool flag); // 0x006B5740
    void PlaySoundSetVoice(int strId, unsigned char force);     // 0x0069FE50
    bool PushAside(CCCreature *other, Vector3 *dir);            // 0x006AC0A0
    int QueueDriveCommand(float x, float y, float z,
                          bool playerIssued); // 0x006A21C0
    void QueueInteractCommand(int otherId, bool initiator,
                              bool skipReposition); // 0x006A3920
    int QueueMoveToLocation(void *pos, int run, float f, int a, int b, int c, int d, int e, int g, int h,
                            int i);                 // 0x0069EF30
    void QueuePerceivedOfGroup(unsigned int group); // 0x006B8470
    int QueueStartConversation(int targetId, void *name, int a,
                               ECBase::ECString *b);          // 0x0069EE80 (b goes to CDataArrays::SetString
                                                              // 0x00A5BA10's string)
    int QueueTurnCommand(float angle);                        // 0x006A22D0
    void RaiseAbilityImpact(CScriptEvent *param_1);           // 0x006AF430
    void RaiseAttackImpact(void *swing, void *impact);        // 0x006A6080
    bool ReapplyGoreThreshold(CAppearance *app);              // 0x006B19B0
    int RebuildAppearanceFromEquipment();                     // 0x006C1BF0
    void RebuildPhysicsAtPosition();                          // 0x006B7530
    bool RecheckWeaponsDrawn(bool a, bool b);                 // 0x006A8580
    void RefreshCommandDisplayStrings();                      // 0x006AE550
    void RefreshControllerInteraction();                      // 0x0069EBD0
    void RefreshEffectList();                                 // 0x006B9470
    void RefreshMeleeRing(unsigned int index);                // 0x006AC510
    void RefreshHandItemStealth();                            // 0x006BC420
    void RefreshInputEffectGroups();                          // 0x0069F200
    void RefreshPoolMemberState();                            // 0x006BBCB0
    int RefreshTriggerMembership(void *oldPos, void *newPos); // 0x006B2F70
    void RefreshWeaponStyleTrees();                           // 0x006B8D40
    void RefreshWieldedWeapons(int slot);                     // 0x006A6640
    void RegisterHandler_AcquireAllItemsMessage();            // 0x006AA130
    void RegisterHandler_AcquireItemMessage();                // 0x006AA0B0
    void RegisterHandler_DisplayFloatyMessage();              // 0x006AA230
    void RegisterHandler_DropItemMessage();                   // 0x006AA1B0
    void RegisterHandler_EquipItemMessage();                  // 0x006BFB80
    void RegisterHandler_HideAbilityHeaderMessage();          // 0x006B9E50
    void RegisterHandler_PlaySoundSetEntryMessage();          // 0x006B9DD0
    void RegisterHandler_SetQuickslotMessage();               // 0x006AA2B0
    void RegisterHandler_SetSoundSetMessage();                // 0x006BFC00
    void RegisterHandler_ShowAbilityHeaderMessage();          // 0x006B0E90
    void RegisterHandler_SwitchWeaponSetMessage();            // 0x006AD5F0
    void RegisterHandler_SwitchWeaponSetNowMessage();         // 0x006AD670
    void RegisterHandler_UnequipItemMessage();                // 0x006BD420
    void ReleaseAreaSlot();                                   // 0x006A0D40
    void ReleaseMeleeRingClaim(int targetId);                 // 0x006A3610
    bool ReleasePortrait();                                   // 0x0069F470
    void ReloadHeldItemModel(unsigned char slot);             // 0x006A0730
    void ReloadHeldItemModels();                              // 0x006A0710
    void RemoveAbility(int abilityId, ECBase::ECString *tag,
                       unsigned char flag);          // 0x006A8A40 (the tag goes on as
                                                     // CCCreatureStats::RemoveAbility 0x0071EF00's tag)
    void RemoveFloaty();                             // 0x0069E4C0
    static void RemoveItemGhostEffect(void *item);   // 0x006BBF10
    static void RemoveItemStealthEffect(void *item); // 0x006BC290
    void RemoveTemporaryAnimationTrees();            // 0x006B5D00
    unsigned char RenderPortrait();                  // 0x0069ED50
    void ReserveAreaSlot(Math::Vector4f *position,
                         const Vector3 &orientation); // 0x006A0CE0 (UpdatePartyAreaSlot 0x006AE780 passes
                                                      // the slot position and a local zero Vector3)
    void ResetPooledCreature();                       // 0x006AB900
    void ResetRootMotion();                           // 0x006A2150
    int ReattachAreasOfEffect(const Math::Vector4f *position,
                              unsigned int areaId);                        // 0x006B3070
    unsigned char UpdateTriggerSet(ECBase::ECDynArray<unsigned int> *ids); // 0x006AE100
    void ResetStealthCheckCountdown(int otherId, bool force);              // 0x006A3690
    void ResetTwitchCountdown(int initial);                                // 0x006A59D0
    void ResumeLookAt();                                                   // 0x006A0040
    void SendPerceptionAppear(CCCreature *other, unsigned char p2,
                              unsigned char p3); // 0x006AFCF0
    bool SetAppearance(CAppearance *requested, bool async, bool flag,
                       bool force);                             // 0x006C1400
    static const float s_wieldBodyOverlayWeight;                // 0x00B0F26C
    void SetBodyOverlayWeightSlot0(float blend);                // 0x006A6D90
    void SetBodyOverlayWeightSlot1(float blend);                // 0x006A6F60
    void SetCombatState(int state);                             // 0x006AE0A0
    void SetControllerInteractionCount(unsigned char count);    // 0x0069EBB0
    void SetCursorTargeted(bool targeted);                      // 0x006AAE00
    void SetDecayDelay(int delay);                              // 0x0069F360
    void SetEffectsActive(bool run);                            // 0x006A0F10
    void SetEquippedItemsEffectsActive(bool active);            // 0x006A00D0
    void SetGender(unsigned char gender);                       // 0x006A68C0
    void SetGhost(int ghost);                                   // 0x006BBFC0
    void SetIsPlayerCharacter(unsigned char isPlayerCharacter); // 0x0069E480
    void SetIsStatue(bool on);                                  // 0x0069F4A0
    void SetLightSubsetIndex(int index);                        // 0x0069E550
    void SetLookAtEnabled(bool enabled);                        // 0x0069EA50
    void SetLookAtOffset(float yaw, float pitch);               // 0x0069EAC0
    void SetLookAtTarget(int id, int slot);                     // 0x0069EAA0
    void SetRacialType(int race);                               // 0x006A7D50
    void SetRootMotionEndTime(int value);                       // 0x00695780
    void SetRootMotionTargetPosition(__m128 *pos);              // 0x00695720
    void SetRootMotionTargetYaw(float yaw);                     // 0x00695750
    void SetSelectionVfx(int param_1, bool param_2);            // 0x006A5F90
    void SetSoundMaterials(bool keepFootstepAndSize);           // 0x006A0910
    void SetStealthEnabled(int enabled);                        // 0x006A2400
    void SetupMovementPath();                                   // 0x006A2A40
    void SignalAttackPending(void *param);                      // 0x006A4000
    int SkipToStateLoop(int from, int to);                      // 0x00696060
    void SnapToGround(float *position);                         // 0x006A5DE0
    void SnapToGround(bool skipOverlapTest);                    // 0x006B1790
    void SnapshotAppearance();                                  // 0x0069F3A0
    void StartRootMotionLunge(__m128 *pos);                     // 0x006A3C50
    static Messages::ClassInfo s_classInfo;
    static Messages::ClassInfo *StaticClassInfo(); // 0x0069F930
    void SteerDrive(float heading, float a, float b,
                    unsigned int flag);                 // 0x006ADCF0
    void StopAllSounds();                               // 0x0069E590
    void StopMovement(bool setStopping);                // 0x006A9430
    bool SwingIsMainHand(void *event);                  // 0x0069E690
    void SwitchModalAbilityOff(unsigned int abilityId); // 0x006B9970
    void SyncPositionFromController();                  // 0x006B2220
    bool ThrottleUpdate(float *param_1);                // 0x006A5200
    void TickApproachTimer();                           // 0x006A2D10
    int TriggerPerception(unsigned int targetId, bool partyMember, CCArea *area, CRoom *room,
                          const Math::Vector4f &position);      // 0x006B32A0
    void TurnToAngle(float angle);                              // 0x006ADE40
    ItemMove Unequip(CCItem *item);                             // 0x006B7690 (hidden ItemMove return slot)
    void UpdateAbilityEffectStatus();                           // 0x006BCF50
    bool UpdateApproachTimeout();                               // 0x0069F150
    void UpdateBodyTilt(float dt);                              // 0x006A7AE0
    void UpdateCanLevelUp();                                    // 0x006ACA10
    void UpdateCoarseSelectionActor();                          // 0x006A6FF0
    void UpdateController(float dt, const Math::Vector4f *pos); // 0x006B6880
    void UpdateControllerExtents();                             // 0x006B11D0
    void UpdateCorpseDecay(int dtMs);                           // 0x006BC670
    void UpdateIdleTwitch();                                    // 0x006AB6E0
    void UpdateLightSubsetIndex();                              // 0x006A5490
    void UpdateLookAt(float dt);                                // 0x0069EAF0
    void *UpdateMapIconPosition(float dt);                      // 0x006A9480
    void UpdateMeleeRingCentre(int ringIndex);                  // 0x006A3060
    void UpdateModelOnScreen();                                 // 0x006A42E0
    void UpdateMovementSoundState(float dt);                    // 0x006AD8F0
    void UpdatePartyAreaSlot();                                 // 0x006AE780
    bool UpdatePortrait();                                      // 0x006AE2D0
    void UpdateSelectionRing(bool param_1);                     // 0x006AAC50
    void UpdateSoundEmitters(float elapsed);                    // 0x006AA4D0
    void UpdateTerrainTilt();                                   // 0x006A7520 (UpdateBodyTilt 0x006A7AE0 calls it
                                                                // with ecx = this, no arguments)
    void UpdateThreatTable();                                   // 0x006AB620
    void FindPerceptionNewcomers(CCArea *area, CRoom *room, bool partyMember, unsigned char *stealthed); // 0x006B8540
    void UpdatePerception();                                                                             // 0x006B89B0
    void UpdateVegetationSound(const float *position);                                                   // 0x006A5510
    void UpdateWeaponTrees(unsigned char isEquip,
                           int eventId); // 0x006A56B0 (ret 8; HandleEquipAnimationEvent 0x006A64B0
                                         // pushes its byte flag unwidened)
    // data members at their proven offsets; secondary base(s) sit inside what
    // follows: ItemPossessor at +0x440; bases occupy +0..+0x440 (CCObject sizeof,
    // structs.csv)
    SmartData::Attribute<bool> isCreature;                                           // +0x444
    SmartData::Attribute<ECBase::ECString> tag;                                      // +0x454
    SmartData::Attribute<TlkString> description;                                     // +0x47C
    SmartData::Attribute<int> rank;                                                  // +0x4B0
    SmartData::Attribute<ECBase::ECString> portrait;                                 // +0x4C0
    SmartData::Attribute<bool> isHostile;                                            // +0x4E8
    SmartData::Attribute<bool> isInParty;                                            // +0x4F8
    SmartData::Attribute<bool> isDeadAttribute;                                      // +0x508
    SmartData::Attribute<CCCreature *, SmartData::PointerMemberLookup> combatTarget; // +0x518
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                         SmartData::IndexedPointerMemberLookup>
        attributes; // +0x528
    SmartData::Attribute<ECBase::ECDynArray<ClassRank *>,
                         SmartData::IndexedPointerMemberLookup> classRanks; // +0x544
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                         SmartData::IndexedPointerMemberLookup>
        heroicStats; // +0x560
    SmartData::Attribute<ECBase::ECDynArray<CCreatureAttribute *>,
                         SmartData::IndexedPointerMemberLookup>
        heroicPartyStats;                                                                          // +0x57C
    SmartData::Attribute<PortraitProperties *, SmartData::PointerMemberLookup> portraitProperties; // +0x598
    SmartData::Attribute<int> floatyType;                                                          // +0x5A8
    SmartData::Attribute<ECBase::ECDynArray<EffectGUIInfo *>,
                         SmartData::IndexedPointerMemberLookup>
        effectList;                                           // +0x5B8
    SmartData::Attribute<bool> paralyzed;                     // +0x5D4
    SmartData::Attribute<bool> poisoned;                      // +0x5E4
    SmartData::Attribute<bool> canChangeEquipment;            // +0x5F4
    SmartData::Attribute<bool> isSummonedCreature;            // +0x604
    SmartData::Attribute<unsigned> summonedCreatureId;        // +0x614
    SmartData::Attribute<bool> inCombatAttribute;             // +0x624
    SmartData::Attribute<unsigned> equipmentLayout;           // +0x634
    SmartData::Attribute<bool> canSwitchWeaponSets;           // +0x644
    SmartData::Attribute<TlkString> currentAction;            // +0x654
    SmartData::Attribute<ECBase::ECString> currentActionIcon; // +0x688
    SmartData::Attribute<TlkString> pendingAction;            // +0x6B0
    SmartData::Attribute<ECBase::ECString> pendingActionIcon; // +0x6E4
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >,
                         SmartData::IndexedMemberLookup>
        minimizedSkillHeaders; // +0x70C
    SmartData::Attribute<ECBase::ECDynArray<SmartData::Attribute<short> >,
                         SmartData::IndexedMemberLookup>
        minimizedTalentHeaders;                    // +0x728
    SyncAlign syncAlign;                           // +0x744
    SmartData::Attribute<float> abilityUpkeepCost; // +0x754
    PlayerSteering *playerSteering;                // +0x764
    LookAt *lookAt;                                // +0x768
    bool lookAtEnabled;                            // +0x76C
    unsigned char unk76D[0x3];
    Physics::PhysicsControllerCapsule *physicsController; // +0x770
    bool snappingToGround;                                // +0x774
    unsigned char unk775[0x3];
    int controllerInteractionCount;     // +0x778
    float controllerRadius;             // +0x77C
    float controllerHeight;             // +0x780
    float controllerCenterY;            // +0x784
    float slopeSlideSpeed;              // +0x788
    PortraitRenderer *portraitRenderer; // +0x78C
    unsigned int bodyBagId;             // +0x790
    bool corpseDecayStarted;            // +0x794
    unsigned char unk795[0x3];
    int placed; // +0x798
    int unk79C;
    Math::Vector4f unk7A0;   // +0x7A0
    CAppearance *appearance; // +0x7B0: InitMembers 0x006B4114 stores a new
                             // CAppearance (0x1F0, CAppearance::CAppearance
                             // 0x0074A440); GETCREATUREGORELEVEL 0x0065D60C calls
                             // CAppearance::ForScript_GetCreatureGoreLevel on it
    bool modelBuildAllowed;  // +0x7B4
    unsigned char unk7B5[0x3];
    CAppearance *appearanceSnapshot;   // +0x7B8 (SnapshotAppearance 0x0069F3A0: new
                                       // CAppearance, CAppearance::CopyFrom
                                       // 0x0074A610 from +0x7B0)
    CAppearance *pendingAppearance;    // +0x7BC
    bool pendingModelUpdate;           // +0x7C0 (OnModelLoaded 0x006C054B..0x006C0559:
                                       // three movzx byte reads pushed as BuildModel's
                                       // update, rebuild, preserve)
    unsigned char pendingModelRebuild; // +0x7C1
    bool pendingModelPreserve;         // +0x7C2
    unsigned char pad7C3;
    SmartData::Attribute<CCCreatureStats *, SmartData::PointerMemberLookup> stats; // +0x7C4
    unsigned char charType;                                                        // +0x7D4
    unsigned char unk7D5[0x3];
    int unk7D8;                         // +0x7D8
    int unk7DC;                         // +0x7DC
    int idleTwitchCountdown;            // +0x7E0
    int unk7E4;                         // +0x7E4
    int package;                        // +0x7E8
    int packageAI;                      // +0x7EC
    int stealthMode;                    // +0x7F0
    float stealthRadius;                // +0x7F4
    unsigned char handItemStealthDirty; // +0x7F8
    bool controllable;                  // +0x7F9
    unsigned short unk7FA;
    ECBase::ECDynArray<void *>
        field_0x7FC;         // +0x7FC (built by ECDynArray<?>::ECDynArray(unsigned) 0x005D27A0 in 0x006BA890)
    LockedQueue lockedQueue; // +0x80C
    ECBase::ECDynArray<void *> field_0x850; // +0x850 (built by 0x005D27A0 in 0x006BA890)
    unsigned char dialogNotEmpty;           // +0x860
    unsigned char unk861[0xF];
    SoundEmitter soundEmitter;        // +0x870
    SoundEmitter soundEmitter2;       // +0x8D0
    int bodySoundMaterial;            // +0x930
    int movementSoundMaterial;        // +0x934
    int mainHandSoundMaterial;        // +0x938
    int offHandSoundMaterial;         // +0x93C
    int unk940;                       // +0x940
    int unk944;                       // +0x944
    SoundEventInstance *field_0x948;  // +0x948
    SoundEventInstance *field_0x94C;  // +0x94C
    int field950;                     // +0x950
    float walkRunBlend;               // +0x954
    unsigned char soundMovementState; // +0x958
    unsigned char unk959[0x3];
    SoundEventInstance *field_0x95C; // +0x95C
    SoundEventInstance *field_0x960; // +0x960
    int unk964;                      // +0x964
    bool unk968;                     // +0x968
    bool unk969;                     // +0x969
    unsigned short unk96A;
    ECBase::ECString soundSetName;     // +0x96C (PlaySoundSetVoice 0x0069FE50 copies
                                       // it with ECString's pool-allocator copy)
    ECBase::ECString soundSetName_988; // +0x988
    SoundSetData soundSetData;         // +0x9A4
    int unk9EC;                        // +0x9EC
    Pathfinding::Vector4f vel9F0;      // +0x9F0 (the constructors 0x006B9ED0, 0x006BA890 store x, y, z only;
                                       // InitMembers 0x006B4070 assigns it with a bare movaps)
    float vegetationSoundDistance;     // +0xA00
    float updateTimer;                 // +0xA04
    int selectionVfxHandle;            // +0xA08
    int selectionVfxRow;               // +0xA0C
    unsigned char cursorTargeted;      // +0xA10
    unsigned char unkA11[0x3];
    int pooledVfxHandle; // +0xA14
    unsigned char unkA18[0x8];
    Math::Vector4f areaSlotPosition;       // +0xA20
    MovementController movementController; // +0xA30
    float bodyTiltA;                       // +0xB30
    float bodyTiltB;                       // +0xB34
    float bodyTiltRateA;                   // +0xB38
    float bodyTiltRateB;                   // +0xB3C
    unsigned char placementDirty;          // +0xB40
    unsigned char applyAtOnce;             // +0xB41
    unsigned short unkB42;
    MeleeRings meleeRings;                // +0xB44
    AttackRecordList attackRecords;       // +0xB54
    CreaturePoolRef creaturePoolRef;      // +0xB60
    SubActionProgress *subActionProgress; // +0xB64
    int lightSubsetIndex;                 // +0xB68
    unsigned char surfaceSoundRow;        // +0xB6C
    unsigned char unkB6D;                 // +0xB6D
    unsigned short unkB6E;
    SmartData::Attribute<bool> userSelected; // +0xB70
    unsigned char seenByParty;               // +0xB80
    unsigned char unkB81[0x3];
    SmartData::Attribute<bool> canLevelUp;               // +0xB84
    int trackable;                                       // +0xB94
    ECBase::ECDynArray<unsigned int> ownedAreasOfEffect; // +0xB98
    ECBase::ECDynArray<unsigned int> triggerSet;         // +0xBA8
    unsigned char unkBB8[0x8];
    ECBase::ECDynArray<void *> unkBC0; // +0xBC0 (built by 0x005D27A0 in 0x006BA890)
    int treasureCategory;              // +0xBD0
    int combatantType;                 // +0xBD4
    int noPermanentDeath;              // +0xBD8 (NoPermDeath: 0 = can die permanently, non-zero = no permanent death)
    int playerId;                      // +0xBDC
    SmartData::Attribute<Equipment *, SmartData::IndexedPointerMemberLookup> equipment; // +0xBE0
    SmartData::Attribute<Inventory *, SmartData::IndexedPointerMemberLookup> inventory; // +0xBF0
    SmartData::Attribute<PartyTactics *, SmartData::PointerMemberLookup> tactics;       // +0xC00
    int unkC10;                                                                         // +0xC10
    int unkC14;                                                                         // +0xC14
    DefaultSet<unsigned long> perceivedIds;                                             // +0xC18
    // ECDynArray: built by ECDynArray<?>::ECDynArray(unsigned) 0x00519A40 in the
    // copy constructor (0x006BAF40); ForScript_ClearPerceptionList 0x006B8D20
    // empties it with ECDynArray::ClearStorage
    ECBase::ECDynArray<unsigned int> pendingHostilityChanged; // +0xC28
    int stealthCheckCountdown;                                // +0xC38
    bool stealthCheckDue;                                     // +0xC3C
    bool effectsDirty;                                        // +0xC3D
    unsigned short unkC3E;
    ECBase::ECDynArray<unsigned int> unkC40; // +0xC40 (built by 0x00519A40 in 0x006BA890)
    int unkC50;                              // +0xC50
    int spawnEventSent;                      // +0xC54
    int loading;                             // +0xC58
    unsigned char unkC5C;                    // +0xC5C
    unsigned char unkC5D[0x3];
    CCCombatData *combatData;              // +0xC60
    unsigned int statsFloaty;              // +0xC64
    unsigned int interactionFloaty;        // +0xC68
    unsigned int offscreenIndicatorFloaty; // +0xC6C
    int itemConditionResult;               // +0xC70
    InteractionParams interaction;         // +0xC74
    float ambientAccumulatorMs;            // +0xC84
    int decayTime;                         // +0xC88
    bool decayDelaySet;                    // +0xC8C
    unsigned char unkC8D[0x3];
    int ghost;        // +0xC90
    bool isStatue;    // +0xC94
    bool inPartyByte; // +0xC95
    unsigned short unkC96;
    float heartbeatPeriod;                                        // +0xC98
    float heartbeatTimer;                                         // +0xC9C
    ECBase::ECDynArray<ECBase::ECString> temporaryAnimationTrees; // +0xCA0
    unsigned int equippableSlotMask;                              // +0xCB0
    SmartData::Attribute<bool> showAsAllyOnMap;                   // +0xCB4
    bool equippedItemsScaled;                                     // +0xCC4
    unsigned char unkCC5[0xB];
    Math::Vector4f roamCenter; // +0xCD0
    float roamDistance;        // +0xCE0
    bool roamReturnPending;    // +0xCE4
    unsigned char unkCE5[0x3];
    int roamCheckTimer;       // +0xCE8
    int approachTimer;        // +0xCEC
    bool approachTimerActive; // +0xCF0
    unsigned char unkCF1[0x3];
    int field_0xCF4;    // +0xCF4
    int importance;     // +0xCF8
    bool modelOnScreen; // +0xCFC
    unsigned char unkCFD[0x3];
    float timeSinceFullUpdate; // +0xD00
    unsigned char unkD04[0xC];
    Math::Vector4f mapIconPosition; // +0xD10
                                    // static_assert(sizeof(CCCreature) == 0xD20);  // structs.csv
};

typedef char CCCreature_size_0xD20[sizeof(CCCreature) == 0xD20 ? 1 : -1];

typedef char CCCreature_isCreature_at_0x444[offsetof(CCCreature, isCreature) == 0x444 ? 1 : -1];
typedef char CCCreature_tag_at_0x454[offsetof(CCCreature, tag) == 0x454 ? 1 : -1];
typedef char CCCreature_description_at_0x47C[offsetof(CCCreature, description) == 0x47C ? 1 : -1];
typedef char CCCreature_rank_at_0x4B0[offsetof(CCCreature, rank) == 0x4B0 ? 1 : -1];
typedef char CCCreature_portrait_at_0x4C0[offsetof(CCCreature, portrait) == 0x4C0 ? 1 : -1];
typedef char CCCreature_isHostile_at_0x4E8[offsetof(CCCreature, isHostile) == 0x4E8 ? 1 : -1];
typedef char CCCreature_isInParty_at_0x4F8[offsetof(CCCreature, isInParty) == 0x4F8 ? 1 : -1];
typedef char CCCreature_isDeadAttribute_at_0x508[offsetof(CCCreature, isDeadAttribute) == 0x508 ? 1 : -1];
typedef char CCCreature_combatTarget_at_0x518[offsetof(CCCreature, combatTarget) == 0x518 ? 1 : -1];
typedef char CCCreature_attributes_at_0x528[offsetof(CCCreature, attributes) == 0x528 ? 1 : -1];
typedef char CCCreature_classRanks_at_0x544[offsetof(CCCreature, classRanks) == 0x544 ? 1 : -1];
typedef char CCCreature_heroicStats_at_0x560[offsetof(CCCreature, heroicStats) == 0x560 ? 1 : -1];
typedef char CCCreature_heroicPartyStats_at_0x57C[offsetof(CCCreature, heroicPartyStats) == 0x57C ? 1 : -1];
typedef char CCCreature_portraitProperties_at_0x598[offsetof(CCCreature, portraitProperties) == 0x598 ? 1 : -1];
typedef char CCCreature_floatyType_at_0x5A8[offsetof(CCCreature, floatyType) == 0x5A8 ? 1 : -1];
typedef char CCCreature_effectList_at_0x5B8[offsetof(CCCreature, effectList) == 0x5B8 ? 1 : -1];
typedef char CCCreature_paralyzed_at_0x5D4[offsetof(CCCreature, paralyzed) == 0x5D4 ? 1 : -1];
typedef char CCCreature_poisoned_at_0x5E4[offsetof(CCCreature, poisoned) == 0x5E4 ? 1 : -1];
typedef char CCCreature_canChangeEquipment_at_0x5F4[offsetof(CCCreature, canChangeEquipment) == 0x5F4 ? 1 : -1];
typedef char CCCreature_isSummonedCreature_at_0x604[offsetof(CCCreature, isSummonedCreature) == 0x604 ? 1 : -1];
typedef char CCCreature_summonedCreatureId_at_0x614[offsetof(CCCreature, summonedCreatureId) == 0x614 ? 1 : -1];
typedef char CCCreature_inCombatAttribute_at_0x624[offsetof(CCCreature, inCombatAttribute) == 0x624 ? 1 : -1];
typedef char CCCreature_equipmentLayout_at_0x634[offsetof(CCCreature, equipmentLayout) == 0x634 ? 1 : -1];
typedef char CCCreature_canSwitchWeaponSets_at_0x644[offsetof(CCCreature, canSwitchWeaponSets) == 0x644 ? 1 : -1];
typedef char CCCreature_currentAction_at_0x654[offsetof(CCCreature, currentAction) == 0x654 ? 1 : -1];
typedef char CCCreature_currentActionIcon_at_0x688[offsetof(CCCreature, currentActionIcon) == 0x688 ? 1 : -1];
typedef char CCCreature_pendingAction_at_0x6B0[offsetof(CCCreature, pendingAction) == 0x6B0 ? 1 : -1];
typedef char CCCreature_pendingActionIcon_at_0x6E4[offsetof(CCCreature, pendingActionIcon) == 0x6E4 ? 1 : -1];
typedef char CCCreature_minimizedSkillHeaders_at_0x70C[offsetof(CCCreature, minimizedSkillHeaders) == 0x70C ? 1 : -1];
typedef char CCCreature_minimizedTalentHeaders_at_0x728[offsetof(CCCreature, minimizedTalentHeaders) == 0x728 ? 1 : -1];
typedef char CCCreature_syncAlign_at_0x744[offsetof(CCCreature, syncAlign) == 0x744 ? 1 : -1];
typedef char CCCreature_abilityUpkeepCost_at_0x754[offsetof(CCCreature, abilityUpkeepCost) == 0x754 ? 1 : -1];
typedef char CCCreature_playerSteering_at_0x764[offsetof(CCCreature, playerSteering) == 0x764 ? 1 : -1];
typedef char CCCreature_lookAt_at_0x768[offsetof(CCCreature, lookAt) == 0x768 ? 1 : -1];
typedef char CCCreature_lookAtEnabled_at_0x76C[offsetof(CCCreature, lookAtEnabled) == 0x76C ? 1 : -1];
typedef char CCCreature_physicsController_at_0x770[offsetof(CCCreature, physicsController) == 0x770 ? 1 : -1];
typedef char CCCreature_snappingToGround_at_0x774[offsetof(CCCreature, snappingToGround) == 0x774 ? 1 : -1];
typedef char
    CCCreature_controllerInteractionCount_at_0x778[offsetof(CCCreature, controllerInteractionCount) == 0x778 ? 1 : -1];
typedef char CCCreature_controllerRadius_at_0x77C[offsetof(CCCreature, controllerRadius) == 0x77C ? 1 : -1];
typedef char CCCreature_controllerHeight_at_0x780[offsetof(CCCreature, controllerHeight) == 0x780 ? 1 : -1];
typedef char CCCreature_controllerCenterY_at_0x784[offsetof(CCCreature, controllerCenterY) == 0x784 ? 1 : -1];
typedef char CCCreature_slopeSlideSpeed_at_0x788[offsetof(CCCreature, slopeSlideSpeed) == 0x788 ? 1 : -1];
typedef char CCCreature_portraitRenderer_at_0x78C[offsetof(CCCreature, portraitRenderer) == 0x78C ? 1 : -1];
typedef char CCCreature_bodyBagId_at_0x790[offsetof(CCCreature, bodyBagId) == 0x790 ? 1 : -1];
typedef char CCCreature_corpseDecayStarted_at_0x794[offsetof(CCCreature, corpseDecayStarted) == 0x794 ? 1 : -1];
typedef char CCCreature_placed_at_0x798[offsetof(CCCreature, placed) == 0x798 ? 1 : -1];
typedef char CCCreature_unk7A0_at_0x7A0[offsetof(CCCreature, unk7A0) == 0x7A0 ? 1 : -1];
typedef char CCCreature_appearance_at_0x7B0[offsetof(CCCreature, appearance) == 0x7B0 ? 1 : -1];
typedef char CCCreature_modelBuildAllowed_at_0x7B4[offsetof(CCCreature, modelBuildAllowed) == 0x7B4 ? 1 : -1];
typedef char CCCreature_appearanceSnapshot_at_0x7B8[offsetof(CCCreature, appearanceSnapshot) == 0x7B8 ? 1 : -1];
typedef char CCCreature_pendingAppearance_at_0x7BC[offsetof(CCCreature, pendingAppearance) == 0x7BC ? 1 : -1];
typedef char CCCreature_pendingModelUpdate_at_0x7C0[offsetof(CCCreature, pendingModelUpdate) == 0x7C0 ? 1 : -1];
typedef char CCCreature_stats_at_0x7C4[offsetof(CCCreature, stats) == 0x7C4 ? 1 : -1];
typedef char CCCreature_charType_at_0x7D4[offsetof(CCCreature, charType) == 0x7D4 ? 1 : -1];
typedef char CCCreature_unk7D8_at_0x7D8[offsetof(CCCreature, unk7D8) == 0x7D8 ? 1 : -1];
typedef char CCCreature_unk7DC_at_0x7DC[offsetof(CCCreature, unk7DC) == 0x7DC ? 1 : -1];
typedef char CCCreature_idleTwitchCountdown_at_0x7E0[offsetof(CCCreature, idleTwitchCountdown) == 0x7E0 ? 1 : -1];
typedef char CCCreature_unk7E4_at_0x7E4[offsetof(CCCreature, unk7E4) == 0x7E4 ? 1 : -1];
typedef char CCCreature_package_at_0x7E8[offsetof(CCCreature, package) == 0x7E8 ? 1 : -1];
typedef char CCCreature_packageAI_at_0x7EC[offsetof(CCCreature, packageAI) == 0x7EC ? 1 : -1];
typedef char CCCreature_stealthMode_at_0x7F0[offsetof(CCCreature, stealthMode) == 0x7F0 ? 1 : -1];
typedef char CCCreature_stealthRadius_at_0x7F4[offsetof(CCCreature, stealthRadius) == 0x7F4 ? 1 : -1];
typedef char CCCreature_handItemStealthDirty_at_0x7F8[offsetof(CCCreature, handItemStealthDirty) == 0x7F8 ? 1 : -1];
typedef char CCCreature_controllable_at_0x7F9[offsetof(CCCreature, controllable) == 0x7F9 ? 1 : -1];
typedef char CCCreature_field_0x7FC_at_0x7FC[offsetof(CCCreature, field_0x7FC) == 0x7FC ? 1 : -1];
typedef char CCCreature_lockedQueue_at_0x80C[offsetof(CCCreature, lockedQueue) == 0x80C ? 1 : -1];
typedef char CCCreature_field_0x850_at_0x850[offsetof(CCCreature, field_0x850) == 0x850 ? 1 : -1];
typedef char CCCreature_dialogNotEmpty_at_0x860[offsetof(CCCreature, dialogNotEmpty) == 0x860 ? 1 : -1];
typedef char CCCreature_soundEmitter_at_0x870[offsetof(CCCreature, soundEmitter) == 0x870 ? 1 : -1];
typedef char CCCreature_soundEmitter2_at_0x8D0[offsetof(CCCreature, soundEmitter2) == 0x8D0 ? 1 : -1];
typedef char CCCreature_bodySoundMaterial_at_0x930[offsetof(CCCreature, bodySoundMaterial) == 0x930 ? 1 : -1];
typedef char CCCreature_movementSoundMaterial_at_0x934[offsetof(CCCreature, movementSoundMaterial) == 0x934 ? 1 : -1];
typedef char CCCreature_mainHandSoundMaterial_at_0x938[offsetof(CCCreature, mainHandSoundMaterial) == 0x938 ? 1 : -1];
typedef char CCCreature_offHandSoundMaterial_at_0x93C[offsetof(CCCreature, offHandSoundMaterial) == 0x93C ? 1 : -1];
typedef char CCCreature_unk940_at_0x940[offsetof(CCCreature, unk940) == 0x940 ? 1 : -1];
typedef char CCCreature_unk944_at_0x944[offsetof(CCCreature, unk944) == 0x944 ? 1 : -1];
typedef char CCCreature_field_0x948_at_0x948[offsetof(CCCreature, field_0x948) == 0x948 ? 1 : -1];
typedef char CCCreature_field_0x94C_at_0x94C[offsetof(CCCreature, field_0x94C) == 0x94C ? 1 : -1];
typedef char CCCreature_field950_at_0x950[offsetof(CCCreature, field950) == 0x950 ? 1 : -1];
typedef char CCCreature_walkRunBlend_at_0x954[offsetof(CCCreature, walkRunBlend) == 0x954 ? 1 : -1];
typedef char CCCreature_soundMovementState_at_0x958[offsetof(CCCreature, soundMovementState) == 0x958 ? 1 : -1];
typedef char CCCreature_field_0x95C_at_0x95C[offsetof(CCCreature, field_0x95C) == 0x95C ? 1 : -1];
typedef char CCCreature_field_0x960_at_0x960[offsetof(CCCreature, field_0x960) == 0x960 ? 1 : -1];
typedef char CCCreature_unk964_at_0x964[offsetof(CCCreature, unk964) == 0x964 ? 1 : -1];
typedef char CCCreature_unk968_at_0x968[offsetof(CCCreature, unk968) == 0x968 ? 1 : -1];
typedef char CCCreature_unk969_at_0x969[offsetof(CCCreature, unk969) == 0x969 ? 1 : -1];
typedef char CCCreature_soundSetName_at_0x96C[offsetof(CCCreature, soundSetName) == 0x96C ? 1 : -1];
typedef char CCCreature_soundSetName_988_at_0x988[offsetof(CCCreature, soundSetName_988) == 0x988 ? 1 : -1];
typedef char CCCreature_soundSetData_at_0x9A4[offsetof(CCCreature, soundSetData) == 0x9A4 ? 1 : -1];
typedef char CCCreature_unk9EC_at_0x9EC[offsetof(CCCreature, unk9EC) == 0x9EC ? 1 : -1];
typedef char CCCreature_vel9F0_at_0x9F0[offsetof(CCCreature, vel9F0) == 0x9F0 ? 1 : -1];
typedef char
    CCCreature_vegetationSoundDistance_at_0xA00[offsetof(CCCreature, vegetationSoundDistance) == 0xA00 ? 1 : -1];
typedef char CCCreature_updateTimer_at_0xA04[offsetof(CCCreature, updateTimer) == 0xA04 ? 1 : -1];
typedef char CCCreature_selectionVfxHandle_at_0xA08[offsetof(CCCreature, selectionVfxHandle) == 0xA08 ? 1 : -1];
typedef char CCCreature_selectionVfxRow_at_0xA0C[offsetof(CCCreature, selectionVfxRow) == 0xA0C ? 1 : -1];
typedef char CCCreature_cursorTargeted_at_0xA10[offsetof(CCCreature, cursorTargeted) == 0xA10 ? 1 : -1];
typedef char CCCreature_pooledVfxHandle_at_0xA14[offsetof(CCCreature, pooledVfxHandle) == 0xA14 ? 1 : -1];
typedef char CCCreature_areaSlotPosition_at_0xA20[offsetof(CCCreature, areaSlotPosition) == 0xA20 ? 1 : -1];
typedef char CCCreature_movementController_at_0xA30[offsetof(CCCreature, movementController) == 0xA30 ? 1 : -1];
typedef char CCCreature_bodyTiltA_at_0xB30[offsetof(CCCreature, bodyTiltA) == 0xB30 ? 1 : -1];
typedef char CCCreature_bodyTiltB_at_0xB34[offsetof(CCCreature, bodyTiltB) == 0xB34 ? 1 : -1];
typedef char CCCreature_bodyTiltRateA_at_0xB38[offsetof(CCCreature, bodyTiltRateA) == 0xB38 ? 1 : -1];
typedef char CCCreature_bodyTiltRateB_at_0xB3C[offsetof(CCCreature, bodyTiltRateB) == 0xB3C ? 1 : -1];
typedef char CCCreature_placementDirty_at_0xB40[offsetof(CCCreature, placementDirty) == 0xB40 ? 1 : -1];
typedef char CCCreature_applyAtOnce_at_0xB41[offsetof(CCCreature, applyAtOnce) == 0xB41 ? 1 : -1];
typedef char CCCreature_meleeRings_at_0xB44[offsetof(CCCreature, meleeRings) == 0xB44 ? 1 : -1];
typedef char CCCreature_attackRecords_at_0xB54[offsetof(CCCreature, attackRecords) == 0xB54 ? 1 : -1];
typedef char CCCreature_creaturePoolRef_at_0xB60[offsetof(CCCreature, creaturePoolRef) == 0xB60 ? 1 : -1];
typedef char CCCreature_subActionProgress_at_0xB64[offsetof(CCCreature, subActionProgress) == 0xB64 ? 1 : -1];
typedef char CCCreature_lightSubsetIndex_at_0xB68[offsetof(CCCreature, lightSubsetIndex) == 0xB68 ? 1 : -1];
typedef char CCCreature_surfaceSoundRow_at_0xB6C[offsetof(CCCreature, surfaceSoundRow) == 0xB6C ? 1 : -1];
typedef char CCCreature_unkB6D_at_0xB6D[offsetof(CCCreature, unkB6D) == 0xB6D ? 1 : -1];
typedef char CCCreature_userSelected_at_0xB70[offsetof(CCCreature, userSelected) == 0xB70 ? 1 : -1];
typedef char CCCreature_seenByParty_at_0xB80[offsetof(CCCreature, seenByParty) == 0xB80 ? 1 : -1];
typedef char CCCreature_canLevelUp_at_0xB84[offsetof(CCCreature, canLevelUp) == 0xB84 ? 1 : -1];
typedef char CCCreature_trackable_at_0xB94[offsetof(CCCreature, trackable) == 0xB94 ? 1 : -1];
typedef char CCCreature_ownedAreasOfEffect_at_0xB98[offsetof(CCCreature, ownedAreasOfEffect) == 0xB98 ? 1 : -1];
typedef char CCCreature_triggerSet_at_0xBA8[offsetof(CCCreature, triggerSet) == 0xBA8 ? 1 : -1];
typedef char CCCreature_unkBC0_at_0xBC0[offsetof(CCCreature, unkBC0) == 0xBC0 ? 1 : -1];
typedef char CCCreature_treasureCategory_at_0xBD0[offsetof(CCCreature, treasureCategory) == 0xBD0 ? 1 : -1];
typedef char CCCreature_combatantType_at_0xBD4[offsetof(CCCreature, combatantType) == 0xBD4 ? 1 : -1];
typedef char CCCreature_noPermanentDeath_at_0xBD8[offsetof(CCCreature, noPermanentDeath) == 0xBD8 ? 1 : -1];
typedef char CCCreature_playerId_at_0xBDC[offsetof(CCCreature, playerId) == 0xBDC ? 1 : -1];
typedef char CCCreature_equipment_at_0xBE0[offsetof(CCCreature, equipment) == 0xBE0 ? 1 : -1];
typedef char CCCreature_inventory_at_0xBF0[offsetof(CCCreature, inventory) == 0xBF0 ? 1 : -1];
typedef char CCCreature_tactics_at_0xC00[offsetof(CCCreature, tactics) == 0xC00 ? 1 : -1];
typedef char CCCreature_unkC10_at_0xC10[offsetof(CCCreature, unkC10) == 0xC10 ? 1 : -1];
typedef char CCCreature_unkC14_at_0xC14[offsetof(CCCreature, unkC14) == 0xC14 ? 1 : -1];
typedef char CCCreature_perceivedIds_at_0xC18[offsetof(CCCreature, perceivedIds) == 0xC18 ? 1 : -1];
typedef char
    CCCreature_pendingHostilityChanged_at_0xC28[offsetof(CCCreature, pendingHostilityChanged) == 0xC28 ? 1 : -1];
typedef char CCCreature_stealthCheckCountdown_at_0xC38[offsetof(CCCreature, stealthCheckCountdown) == 0xC38 ? 1 : -1];
typedef char CCCreature_stealthCheckDue_at_0xC3C[offsetof(CCCreature, stealthCheckDue) == 0xC3C ? 1 : -1];
typedef char CCCreature_effectsDirty_at_0xC3D[offsetof(CCCreature, effectsDirty) == 0xC3D ? 1 : -1];
typedef char CCCreature_unkC40_at_0xC40[offsetof(CCCreature, unkC40) == 0xC40 ? 1 : -1];
typedef char CCCreature_unkC50_at_0xC50[offsetof(CCCreature, unkC50) == 0xC50 ? 1 : -1];
typedef char CCCreature_spawnEventSent_at_0xC54[offsetof(CCCreature, spawnEventSent) == 0xC54 ? 1 : -1];
typedef char CCCreature_loading_at_0xC58[offsetof(CCCreature, loading) == 0xC58 ? 1 : -1];
typedef char CCCreature_unkC5C_at_0xC5C[offsetof(CCCreature, unkC5C) == 0xC5C ? 1 : -1];
typedef char CCCreature_combatData_at_0xC60[offsetof(CCCreature, combatData) == 0xC60 ? 1 : -1];
typedef char CCCreature_statsFloaty_at_0xC64[offsetof(CCCreature, statsFloaty) == 0xC64 ? 1 : -1];
typedef char CCCreature_interactionFloaty_at_0xC68[offsetof(CCCreature, interactionFloaty) == 0xC68 ? 1 : -1];
typedef char
    CCCreature_offscreenIndicatorFloaty_at_0xC6C[offsetof(CCCreature, offscreenIndicatorFloaty) == 0xC6C ? 1 : -1];
typedef char CCCreature_itemConditionResult_at_0xC70[offsetof(CCCreature, itemConditionResult) == 0xC70 ? 1 : -1];
typedef char CCCreature_interaction_at_0xC74[offsetof(CCCreature, interaction) == 0xC74 ? 1 : -1];
typedef char CCCreature_InteractionParams_size_0x10[sizeof(CCCreature::InteractionParams) == 0x10 ? 1 : -1];
typedef char CCCreature_ambientAccumulatorMs_at_0xC84[offsetof(CCCreature, ambientAccumulatorMs) == 0xC84 ? 1 : -1];
typedef char CCCreature_decayTime_at_0xC88[offsetof(CCCreature, decayTime) == 0xC88 ? 1 : -1];
typedef char CCCreature_decayDelaySet_at_0xC8C[offsetof(CCCreature, decayDelaySet) == 0xC8C ? 1 : -1];
typedef char CCCreature_ghost_at_0xC90[offsetof(CCCreature, ghost) == 0xC90 ? 1 : -1];
typedef char CCCreature_isStatue_at_0xC94[offsetof(CCCreature, isStatue) == 0xC94 ? 1 : -1];
typedef char CCCreature_inPartyByte_at_0xC95[offsetof(CCCreature, inPartyByte) == 0xC95 ? 1 : -1];
typedef char CCCreature_heartbeatPeriod_at_0xC98[offsetof(CCCreature, heartbeatPeriod) == 0xC98 ? 1 : -1];
typedef char CCCreature_heartbeatTimer_at_0xC9C[offsetof(CCCreature, heartbeatTimer) == 0xC9C ? 1 : -1];
typedef char
    CCCreature_temporaryAnimationTrees_at_0xCA0[offsetof(CCCreature, temporaryAnimationTrees) == 0xCA0 ? 1 : -1];
typedef char CCCreature_equippableSlotMask_at_0xCB0[offsetof(CCCreature, equippableSlotMask) == 0xCB0 ? 1 : -1];
typedef char CCCreature_showAsAllyOnMap_at_0xCB4[offsetof(CCCreature, showAsAllyOnMap) == 0xCB4 ? 1 : -1];
typedef char CCCreature_equippedItemsScaled_at_0xCC4[offsetof(CCCreature, equippedItemsScaled) == 0xCC4 ? 1 : -1];
typedef char CCCreature_roamCenter_at_0xCD0[offsetof(CCCreature, roamCenter) == 0xCD0 ? 1 : -1];
typedef char CCCreature_roamDistance_at_0xCE0[offsetof(CCCreature, roamDistance) == 0xCE0 ? 1 : -1];
typedef char CCCreature_roamReturnPending_at_0xCE4[offsetof(CCCreature, roamReturnPending) == 0xCE4 ? 1 : -1];
typedef char CCCreature_roamCheckTimer_at_0xCE8[offsetof(CCCreature, roamCheckTimer) == 0xCE8 ? 1 : -1];
typedef char CCCreature_approachTimer_at_0xCEC[offsetof(CCCreature, approachTimer) == 0xCEC ? 1 : -1];
typedef char CCCreature_approachTimerActive_at_0xCF0[offsetof(CCCreature, approachTimerActive) == 0xCF0 ? 1 : -1];
typedef char CCCreature_field_0xCF4_at_0xCF4[offsetof(CCCreature, field_0xCF4) == 0xCF4 ? 1 : -1];
typedef char CCCreature_importance_at_0xCF8[offsetof(CCCreature, importance) == 0xCF8 ? 1 : -1];
typedef char CCCreature_modelOnScreen_at_0xCFC[offsetof(CCCreature, modelOnScreen) == 0xCFC ? 1 : -1];
typedef char CCCreature_timeSinceFullUpdate_at_0xD00[offsetof(CCCreature, timeSinceFullUpdate) == 0xD00 ? 1 : -1];
typedef char CCCreature_mapIconPosition_at_0xD10[offsetof(CCCreature, mapIconPosition) == 0xD10 ? 1 : -1];
typedef char CCCreature_size_0xD20[sizeof(CCCreature) == 0xD20 ? 1 : -1];
