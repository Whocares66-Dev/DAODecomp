#pragma once
// The real SmartData::Attribute first: CGameObject.h then uses it, not its
// legacy declaration.
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "SmartData/ExternalStorage.h"
#include "TlkString.h"
#include "Quaternion.h"
#include "CResRef.h"
#include "ResRef.h"
#include "ScriptVariableTable.h"
#include "Core/ListQueue.h"
#include "dao_x87.h"
#include <stddef.h>
#include <list>
#include <set>
#include <vector>
class CDataArrays;
class CommandParameterBlock;
namespace Gff4 { class StructReader; }
class AnimBase;
class RootMotion;
class AnimationRequest;
class EffectList;
class CRoom;
class CurrentActionQueue;
namespace Gff4
{
class Template;
}
namespace Graphics
{
class IBaseObject;
}
namespace GraphicsStructures
{
class Object;
}
class CCCreature;
class EventListener;
class CCArea;
class SubActionProgress;
class SubAction;
class CScriptEvent;
class ObjectTimer;
class Command;
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder
{
  public:
    CCObject(unsigned char objectType, int objectId); // 0x00699670
    CCObject(const CCObject &other);                  // 0x007515D0
    virtual ~CCObject();                              // 0x0069A140
    // CGameObject's slots CCObject overrides (CCTrigger's tables, 0x00B1FEF4)
    virtual void SetId(int id);      // slot 1, 0x00694CD0
    virtual CCObject *AsObject();    // slot 6: every CCObject table has the folded Stub::ReturnThis 0x0079AF30
    virtual SEffectsHolder *AsEffectsHolder(); // slot 15: the folded Stub::GetThisPlus_0x70_OrNull 0x00639D40 (its
                                     // SEffectsHolder)
    virtual unsigned char LoadPlacementFromStruct(Gff4::StructReader *gff4Struct,
                                                  int b); // slot 22, 0x00697B50
    virtual void SaveToStruct(Gff4::BlockRef *saveBlock);           // slot 21, 0x00697EE0
    virtual int ReadFields(CResGFF *gff, unsigned int *gffStruct,
                           unsigned int flags);   // slot 23, 0x0069AAD0
    virtual void GetDebugString(ECBase::ECString *outString); // slot 24, 0x00694D10
    // SEffectsHolder's slots CCObject overrides (table at +0x70, 0x00B1FDCC)
    virtual EffectList *vf04();                               // slot 1, 0x0069A0D0
    virtual EffectList *GetEffectList();                      // slot 2, 0x0069A0D0
    virtual void QueueEffectAnimation(CGameEffect *effect);   // 0x006977C0
    virtual unsigned int Get();                               // slot 8, 0x00639DA0 (folded: CCParty::GetOwnerId)
    virtual unsigned char GetObjectType();                    // 0x00699F20
    void GetOffscreenIndicatorPosition(int *outX, int *outY); // 0x006960C0
    virtual void RunEventScript(int event_id);                // slot 10, 0x0069A130 (through an adjustor{112} thunk)
    virtual ObjectTimer *GetObjectTimer();                           // 0x0069A0C0
    virtual void PlayAnimation(unsigned int animId);          // 0x00699F30
    virtual int CreateVisualForEffect(CGameEffect *effect);          // slot 15, 0x00695E70 (renamed by addr-lib from
                                                              // StartEffectVfx, 2026-11-24)
    virtual int CreateVisual(VisualEffectParams *a0, int a1, int a2, int a3,
                             int a4); // 0x00697830
    virtual void RemoveVfx(int handle,
                           int immediate);                 // slot 17, 0x00695360 (table 0x00B0ED8C)
    virtual void ApplyCameraShake(CGameEffect *effect);           // 0x00695FE0
    virtual void SetAnimationPaused(unsigned char paused); // slot 19, 0x00695380 (table 0x00B0ED8C)
    virtual int GetModelLodLevel();                        // 0x00695DE0
    virtual bool IsActive();                               // 0x00699FA0
    virtual void SetFadeScale(float value);                // slot 23, 0x00699F60 (table 0x00B1FDCC; stores
                                                           // fadeScale +0x198 through the +0x70 this)
    virtual AnimBase *GetAnimation();                      // slot 24, 0x0069A000 (table 0x00B1FDCC; returns animBase
                                                           // +0x154 through the +0x70 this)
    virtual bool IsNotDeathblowing();                      // slot 26, 0x006953C0 (table 0x00B1FDCC; through the
                                                           // +0x70 this)
    virtual Math::Vector4f *GetStrikePoint(Math::Vector4f *out,
                                           const Math::Vector4f *from); // slot 29, 0x0069A090
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(const Math::Vector4f *position,
                                   int flag); // slot 31, 0x00697AE0
    virtual void OnOrientationChanged();
    virtual bool InMeleeReach(CCCreature *other, Math::Vector4f *param_2);
    virtual int LoadFromStruct(Gff4::BlockRef *saveStruct); // slot 34, 0x00698ED0
    virtual void RemoveVisualEffects();
    virtual void vf90(int);
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim,
                                        int flag);
    virtual float PersonalSpace();
    virtual CCArea *GetArea(); // slot 40, 0x00695CD0
    CCArea *Area();            // 0x00695180: the area object for areaId (non-virtual)
    // slot 41; a bool: CCArea::SetCurrent 0x0068818A pushes its bool argument
    // unextended (push ebx after test bl,bl)
    virtual void RequestAILevelUpdate(bool current);
    virtual unsigned char IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int GetAnimBaseField_0xBC();
    virtual bool OnAnimationEvent(void *event, bool skip);
    virtual void vfBC(int);
    virtual void vfC0();
    virtual CCObject *GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void *data, int b, int c);
    virtual unsigned char OnAnimEventAnimationDone(void *eventRecord);
    virtual bool FadeOutFinishedAnimation(void *event);
    virtual unsigned char OnAnimEventBlendStart(void *eventRecord);
    virtual void PlayImpactSound(int weaponMaterial, Math::Vector4f *position);
    virtual unsigned char RaiseProjectileLaunched(void *eventRecord);
    virtual unsigned char OnAnimEventDetonateEmitter(void *eventRecord);
    virtual unsigned char OnAnimEventGameSpeed(void *eventRecord);
    virtual unsigned char OnAnimEventVFXInstant(void *eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
    virtual void ConsumeAmmunition();
    virtual void SetLocation(CCArea *area, const Math::Vector4f *position, int flag);
    virtual void RemoveFromArea();
    virtual short GetAction(unsigned int param_1);
    virtual void AddToScene(void *scene);
    virtual void ResetVisualState();
    virtual Graphics::IBaseObject *GetModelObject(); // slot 67, 0x0069A100: jmp to GetCurrentModel
    Graphics::IBaseObject *GetCurrentModel();        // 0x006958D0: the direct body, called by 49 sites
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual void MoveTo(float dt, Math::Vector4f *position,
                        RootMotion *rootMotion); // slot 71: ret 0xC (CCObject's Stub::NoOp_12);
                                                 // CCObject::ApplyRootMotion 0x00695A01 passes dt
                                                 // (fld), its position and &anim->rootMotion;
                                                 // CCCreature's 0x006BBB70 compares the position
                                                 // with Vector3::NotEquals
    virtual int GetHealth()
    {
        return -1;
    }
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth()
    {
        return -1;
    }
    virtual void SetMaxHealth(int value);
    virtual void ForScript_SetLocName(const LocString &locName);
    virtual void SetShownInRoom(unsigned char on);
    virtual bool GetShownInRoom();
    virtual void SetVisible(bool visible); // slot 79, 0x0069A950 (its matched source takes bool, mov
                                           // bl,[esp+0xc]); SetActive 0x00698D81 pushes 1 / 0
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void SetAILevel(int level);
    virtual void UpdateAILevel();
    virtual void RestoreState() = 0; // slot 86
    virtual void Update() = 0;       // slot 87
    virtual void AIUpdate(float dt); // slot 88
    virtual void ForScript_SetPlot(unsigned char p);
    virtual int IsImmortal(); // slot 90, 0x00560070: mov eax,[ecx+0x2C0] (the int
                              // immortal), shared with CCPlaceable/CCItem
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress *GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void *otherObject, unsigned char runNow);
    virtual int ContainsPoint(const float *point); // slot 96
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual void UpdatePlotMarker();
    virtual bool IsPickable();  // slot 100 (0x0069A020 for both: folded)
    virtual bool IsUsableNow(); // slot 101
    virtual void ForScript_DestroyObject(int param_1);
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual bool IsRoomInView();
    virtual void UpdateInteractionMarker(bool force,
                                         bool highlightHeld); // slot 106: a bool (SetVisible 0x0069AAA7 stores
                                                              // Input::IsDown's al in a byte and pushes the dword
                                                              // unextended)
    virtual void SetHighlighted(bool value);
    virtual float GetHeight(bool a);
    virtual void SetMouseOver(int value); // 0x0069A110; an int: the override CCCreature::SetMouseOver
                                          // 0x0069FFF0 loads the dword and passes it on
    virtual void SetGlow(int param_1);
    virtual void AppendModelObjects(
        std::vector<GraphicsStructures::Object *> *outVector); // slot 111, 0x0069A920: pushes GetModelObject() with
                                                               // std::vector<GraphicsStructures::Object *>::push_back
                                                               // 0x0049D170
    void SetModelRoom();                                       // 0x006951A0
    void UpdateGlow();                                         // 0x006965E0
    int IsEventEnabled(unsigned int key);                      // 0x00698490: int (xor eax,eax; sete
                                                               // al; RaiseEnterOrExitEvent 0x006988AF
                                                               // compares eax with 1)
    void QueuePlayerCommand(int, CDataArrays *, int);
    Core::ListQueue<unsigned int> *GetProjectileQueue(); // 0x006984F0
    void RunEventScript(CScriptEvent *&);
    void ForScript_ClearAllCommands(bool a, bool b);              // 0x0073C930
    void RefreshGroundCache();                                    // 0x006954C0
    void SetPosition(const Math::Vector4f *position, bool force); // 0x00695540
    void SetOrientation(const __m128 *v);                         // 0x00694CE0
    unsigned char IsRootMotionClipHeld();
    int RequestPath(CCCreature *creature, const Math::Vector4f *target,
                    const Math::Vector4f *overrideStart); // 0x0073EA80
    void ReleaseAnimation();                              // 0x00752B80
    bool CreateAnimBase(int arg);                         // 0x00694DB0
    unsigned char IsAnimationLooping(int animId);         // 0x00695390
    void SetNextAnimation(int animId);                    // 0x006956D0
    int GetNextAnimation();                               // 0x00695700
    void UpdateRoom();                                    // 0x00695D70
    void ReplayEffectAnimation(unsigned char flag);       // 0x006964D0
    void SetObjectInteractive(unsigned char value);       // 0x0069BA70
    unsigned char GetObjectInteractive();                 // 0x0069A020: mov al,[ecx+0x42C] (interactive)
    void AddInteractiveEffect();                          // 0x0069B900
    void ApplyShownInRoomFlag();                          // 0x0069A7A0
    // save-template builders: each adds its fields to a Gff4::Template (the
    // second argument is the registry, unused by most)
    static void __cdecl SaveSchema_ScriptVarTable(Gff4::Template *builder,
                                                  int unused); // 0x00695280
    static void __cdecl SaveSchema_IdTagPosition(Gff4::Template *builder,
                                                 int arg2); // 0x0069B660
    static void __cdecl SaveSchema_TemplateResRef(Gff4::Template *builder,
                                                  int unused); // 0x0069B6A0
    static void __cdecl SaveSchema_Orientation(Gff4::Template *builder,
                                               int unused); // 0x0069B6C0
    static void __cdecl SaveSchema_Active(Gff4::Template *builder,
                                          int unused); // 0x0069B6E0
    // methods of the matched units (the signatures their files compile with)
    int AddApproachRangedSubAction(CGameObject *owner, unsigned int targetId, int flag1, float f0, float f1, int unused,
                                   int front);     // 0x007A1BD0
    void AddAttachedObject(unsigned int objectId); // 0x00698C70
    int AddCommand(Command *command, int where,
                   int mode); // 0x0073CD10 (the library's name; was QueueCommand)
    int AddMoveToLocationSubAction(CCObject *object, Math::Vector4f *position, unsigned char flag, float value, int a,
                                   int b); // 0x007A1B00
    static int __cdecl AddPlayAnimationSubAction(CCObject *self, int param_2, int param_3, int param_4, int param_5,
                                                 int param_6,
                                                 int *param_7); // 0x007A5FC0
    void AddSubAction(int a, CDataArrays *b, int front, unsigned char c,
                      int d); // 0x0073D4D0
    int AddSubAction41(CCObject *owner, unsigned int targetId, float distance, int value,
                       int front); // 0x007A1D70
    int AddWaitSubAction(CCObject *owner, int delayMs,
                         int front); // 0x007A1CC0
    int AnimationLength(int id);     // 0x00694E50
    bool ApplyFade(bool force);      // 0x00695080
    unsigned char BeginConversation(unsigned int targetId,
                                    const ECBase::ECString *dialogName); // 0x006976B0
    int BlendLength(int lengthMs, float x);                              // 0x00694FE0
    void ClearCurrentCommand(int result, int immediateEvent, unsigned char hard,
                             unsigned char andStatic); // 0x0073C730
    void OnCommandCleared();                           // 0x005BDCF0 (folded no-op)
    void ClearModelStateMasks();                       // 0x00696AB0
    void DebugTraceByTag(int a, const ECBase::ECString &tag,
                         const ECBase::ECString &c); // 0x00695620
    void DeliverEventScript(CScriptEvent *&ev,
                            ECBase::ECString *name);   // 0x006985F0
    void DispatchAnimationEvents(bool soundOnly);      // 0x0069A600
    EventListener *FindEventListener(int eventType); // 0x00697350
    int FindNearestByTag(ECBase::ECString *tag, unsigned char includeInactive, float maxDistance,
                         unsigned char *found);                  // 0x006973B0
    int ForScript_IsDead();                                      // 0x00695300
    void ForScript_RemoveCommand(short commandId);               // 0x0073C9E0
    void ForScript_RemoveCommandByIndex(unsigned short param_1); // 0x0073CA90
    float GetAppliedFade();                                      // 0x00695140
    int GetCommandByIndex(unsigned short param_1);               // 0x0073C6D0
    Command *GetCurrentCommand();                                // 0x0073C5F0: [[this+0x2DC]],
                                                                 // CurrentActionQueue::command
    int GetCurrentCommandType();                                 // 0x0073C600
    float GetFadeTargetAlpha();                                  // 0x00695A60
    float GetInteractionRadius();                                // 0x006953D0
    ECBase::ECString *GetNameText();                                         // 0x00640310
    void SetNameText(ECBase::ECString *text);                    // 0x00616BF0 (folded: Stub::SetAttribute_0xD4): sets
                                                                 // nameAttribute's text, then notifies
    int GetPlayingAnimation();                                   // 0x006956B0
    Command *GetPreviousCommand();                               // 0x0073C5E0: previousCommand (+0x2C8)
    unsigned int GetUnavailableLevels();                         // 0x00695240
    bool HasAnimation(int id);                                   // 0x00694E70
    unsigned char HasAnimationModel();                           // 0x00694FC0
    unsigned char HasCommandOfType(int type);                    // 0x0073C650
    int IsAnimationActive(int row);                              // 0x00694E20
    void LinkSubAction(SubAction *subAction,
                       int front);                           // 0x0073CF20: pushes it on currentActionQueue->subActions
                                                             // (AddSubAction 0x0073D4D0 passes the new SubAction)
    unsigned int ListPopFront();                             // 0x00698460
    void MoveLinkedObjects();                                // 0x006969F0
    static float PersonalSpaces(int *param_1, int *param_2); // 0x00695320
    void PlayOnAnimBase(unsigned int anim, float speed, float blend, float zero, ECBase::ECString *name1, ECBase::ECString *name2,
                        bool rootMotion); // 0x006958F0 (pushes rootMotion unchanged as
                                          // SetCurrentAnimation's bool, tests bl)
    void PlayOverlayAnimation(int animId, unsigned char force,
                              float blend);        // 0x00696B50
    void QueueExecuteEffect(CGameEffect *param_1); // 0x00695F20
    int QueueJumpToLocation(Math::Vector4f *position, int area, int flag, int a4,
                            int a5);                                                               // 0x0073D080
    void QueueLoopingAnimationRequest(unsigned int animId, int durationMs, float speed, int flag); // 0x0069A6E0
    int QueueNewCommand(int type, CDataArrays * a2, int a3, int a4, int a5, int a6,
                        unsigned char a7);                                                      // 0x0073D000
    void QueueOnceAnimationRequest(unsigned int animId, int durationMs, float speed, int flag); // 0x0069A740
    int QueuePlayAnimation(CommandParameterBlock *block, int a2, int a3, int a4);                                // 0x0073D150
    void RemoveAttachedObject(unsigned int objectId);                                           // 0x006983D0
    void RemoveInteractiveEffect();                                                             // 0x0069B830
    void ResetFade();                                                                           // 0x006951D0
    void RestoreLodState();                                                                     // 0x006952C0
    void ResumeEffects();                                                                       // 0x006978F0
    int RunCurrentCommand(int a, int b, unsigned int dt);                                       // 0x0073CB60
    void RunScriptWithEvent(CScriptEvent *scriptEvent, ECBase::ECString *script);                                   // 0x00697310
    void SaveLodState();                                                                        // 0x006952A0
    static void __cdecl SaveSchema_EffectList(Gff4::Template *schema,
                                              void *builder); // 0x00695290
    static void SaveSchema_Immortal(Gff4::Template *builder,
                                    int unused); // 0x0069B720
    static void SaveSchema_InteractionRadius(Gff4::Template *builder,
                                             int unused); // 0x0069B700
    static void SaveSchema_IsPlotGiver(Gff4::Template *builder,
                                       int unused);         // 0x0069B760
    static void SaveSchema_Plot(Gff4::Template *builder, int unused); // 0x0069B740
    void SetEventEnabled(int event, int enable);            // 0x00698C00
    void SetEventScript(ECBase::ECString *name);                        // 0x00651A90
    void SetFade(float alpha, bool flag);                   // 0x00695060
    void SetMapNoteVisible(unsigned char visible);          // 0x00697970
    void SetModelFlag0x80(unsigned char set);               // 0x00695C90
    void SetPreviousCommand(Command *command);                 // 0x0073CB20
    void SetRoom(CRoom *r);                                 // 0x00695D10
    void SetSceneControlled(unsigned int scene);            // 0x00698E50
    void SetTag(ECBase::ECString *tag);                                 // 0x00696590
    void SetUnavailableLevels(unsigned int mask);           // 0x00695220
    void SetVisibilityImmediate(unsigned char visible);     // 0x00695C20
    void SetVisibilityTarget(unsigned char visible);        // 0x00695C00
    void StartNextCommand();                                // 0x0073C7D0
    void StepCommands(int p1, int p2);                      // 0x0073D320
    void UnregisterEventListener(unsigned int listenerId,
                                 int eventType); // 0x006983A0
    void RegisterEventListener(unsigned int listener,
                               int eventType); // 0x0069B270 (ret 8)
    void UpdateFade();                         // 0x00695A90
    // +0x78: the attributes the constructor 0x00699670 builds (names Tag,
    // WorldPositionX, WorldPositionY, WorldOrientationY)
    SmartData::Attribute<ECBase::ECString, SmartData::NoMemberLookup, SmartData::ExternalStorage,
                         SmartData::ObserverNotification>
        tagAttribute;                              // +0x78
    SmartData::Attribute<float> worldPositionX;    // +0x88
    SmartData::Attribute<float> worldPositionY;    // +0x98
    SmartData::Attribute<float> worldOrientationY; // +0xA8
    ECBase::ECString tagText;                      // +0xB8: the tag (SetTag assigns it; the module's
                                                   // named-object map is keyed by it)
    SmartData::Attribute<TlkString> nameAttribute; // +0xD4 (0x34 bytes)
    ECBase::ECDynArray<unsigned int> attachedIds;  // +0x108: ids of attached objects
    unsigned int attachedToId;                     // +0x118: id of the object this one is attached
                                                   // to, -1 when none
    int unk11C;
    Math::Vector4f position;                        // +0x120
    Math::Vector4f orientation;                     // +0x130
    Quaternion placementRotation;                   // +0x140
    int roomId;                                     // +0x150
    AnimBase *animBase;                             // +0x154
    EffectList *effectList;                         // +0x158
    Core::ListQueue<unsigned int> *projectileQueue; // +0x15C
    int reserved160;
    int visualStateLocked;
    ECBase::ECDynArray<AnimationRequest *> animationRequestsOnce;    // +0x168
    ECBase::ECDynArray<AnimationRequest *> animationRequestsLooping; // +0x178
    int reserved188;
    unsigned char visibilityState;  // +0x18C
    unsigned char visibilityTarget; // +0x18D
    unsigned char unk18E;
    unsigned char unk18F;
    float fadeValue; // +0x190
    float appliedFadeValue;
    float fadeScale; // +0x198: constructed 1.0
    float appliedFadeScale;
    int reserved1A0;
    bool fadeFlag; // +0x1A4: bool (ApplyFade 0x00695101 and UpdateFade push it
                   // zero-extended, unnormalized, as SetOpacity's / SetFade's
                   // bool)
    unsigned char appliedFadeFlag;
    unsigned char unk1A6;
    unsigned char unk1A7;
    int reserved1A8;
    unsigned char visible; // +0x1AC
    unsigned char unk1AD;
    unsigned char unk1AE;
    unsigned char unk1AF;
    Math::Vector4f groundVector;    // +0x1B0
    float groundHeight;             // +0x1C0
    unsigned char groundCacheValid; // +0x1C4
    unsigned char unk1C5;
    unsigned char unk1C6;
    unsigned char unk1C7;
    int visibilityLock;              // +0x1C8
    ECBase::ECString wsA;            // +0x1CC
    ECBase::ECString wsB;            // +0x1E8
    ECBase::ECString wsC;            // +0x204
    ECBase::ECString wsD;            // +0x220
    unsigned char shownInRoom;       // +0x23C
    unsigned char notHeldByCutscene; // +0x23D
    unsigned char sceneControlled;   // +0x23E
    unsigned char unk23F;
    int lodClass; // +0x240
    float lodCost;
    int reserved248;
    float reserved24C;
    unsigned char unusedFlag250; // +0x250 (cleared by slot 69)
    unsigned char unk251;
    unsigned char unk252;
    unsigned char unk253;
    unsigned int areaId;             // +0x254: the area the object is in (the destructor and
                                     // RemoveFromArea write -1)
    unsigned char animBaseCreated;   // +0x258
    unsigned char isPlotDestination; // +0x259
    unsigned char isPlotGiver;       // +0x25A
    unsigned char unk25B;
    SmartData::Attribute<bool> mapNoteVisibleAttribute; // +0x25C
    ECBase::ECString eventScriptName;                   // +0x26C
    unsigned char eventScriptSet;                       // +0x288
    unsigned char unk289;
    unsigned char unk28A;
    unsigned char unk28B;
    std::set<int> disabledEvents;                            // +0x28C
    ECBase::ECDynArray<EventListener *> eventListeners; // +0x298: FindEventListener 0x00697350 reads an out-of-range
                                                             // index as ECDynArray<EventListener*>::s_default
                                                             // 0x00C330E0
    CScriptEvent *currentScriptEvent;                        // +0x2A8
    CScriptEvent *redirectedEvent;                           // +0x2AC
    int aiLevel;                                             // +0x2B0
    int aiLevelLock;                // +0x2B4: 0x00659EC5 (the SetAILevel script command sets it
                                    // to 1)
    ObjectTimer *objectTimer;       // +0x2B8: 0x00699A9A (CCObject::CCObject allocates it)
    unsigned char destroyable;      // +0x2BC: 0x00699AFD (constructed 1)
    unsigned char destroyRequested; // +0x2BD: 0x00696A60 (ForScript_DestroyObject
                                    // returns when set)
    unsigned char unk2BE;
    unsigned char unk2BF;
    int immortal;                // +0x2C0: 0x00699FE4 (ForScript_Engine_SetImmortal)
    unsigned char plot;          // +0x2C4: 0x00699FD4 (ForScript_SetPlot)
    unsigned char active;        // +0x2C5: 0x00698D02 (SetActive writes it; IsActive reads it)
    unsigned char alwaysVisible; // +0x2C6: 0x00661C58
    unsigned char unk2C7;
    Command *previousCommand;                // +0x2C8: 0x0069995E (constructed 0)
    Core::ListQueue<Command *> commandQueue; // +0x2CC
    CurrentActionQueue *currentActionQueue;  // +0x2DC
    ScriptVariableTable scriptVariables;     // +0x2E0 (0xD4 bytes)
    int lastHostileActor;
    int reactionOverrideSet;   // +0x3B8
    int reactionOverrideValue; // +0x3BC
    int groupId;               // +0x3C0
    int teamId;                // +0x3C4
    int originalTeamId;
    float interactionRadius; // +0x3CC
    int animPlayFlag;
    int commandResult; // +0x3D4: constructed 0x80000000
    ResRef resRef;     // +0x3D8 (0x41 bytes)
    unsigned char unk419;
    unsigned char unk41A;
    unsigned char unk41B;
    CRoom *room;                       // +0x41C
    unsigned char manualPlacement;     // +0x420
    unsigned char deactivationPending; // +0x421
    unsigned char unk422;
    unsigned char unk423;
    unsigned int savedUnavailableLodLevels;
    int savedModelLodLevel;
    unsigned char interactive; // +0x42C: constructed 1
    unsigned char highlighted; // +0x42D
    unsigned char areaTargetHighlight;
    unsigned char mouseOver;
    unsigned char dragSelectHighlight;
    unsigned char registeredInWorld; // +0x431
    unsigned char unk432[14];
};

typedef char CCObject_tagAttribute_at_0x78[offsetof(CCObject, tagAttribute) == 0x78 ? 1 : -1];
typedef char CCObject_nameAttribute_at_0xD4[offsetof(CCObject, nameAttribute) == 0xD4 ? 1 : -1];
typedef char CCObject_attachedIds_at_0x108[offsetof(CCObject, attachedIds) == 0x108 ? 1 : -1];
typedef char CCObject_placementRotation_at_0x140[offsetof(CCObject, placementRotation) == 0x140 ? 1 : -1];
typedef char CCObject_wsA_at_0x1CC[offsetof(CCObject, wsA) == 0x1CC ? 1 : -1];
typedef char CCObject_mapNoteVisibleAttribute_at_0x25C[offsetof(CCObject, mapNoteVisibleAttribute) == 0x25C ? 1 : -1];
typedef char CCObject_eventScriptName_at_0x26C[offsetof(CCObject, eventScriptName) == 0x26C ? 1 : -1];
typedef char CCObject_disabledEvents_at_0x28C[offsetof(CCObject, disabledEvents) == 0x28C ? 1 : -1];
typedef char CCObject_eventListeners_at_0x298[offsetof(CCObject, eventListeners) == 0x298 ? 1 : -1];
typedef char CCObject_commandQueue_at_0x2CC[offsetof(CCObject, commandQueue) == 0x2CC ? 1 : -1];
typedef char CCObject_scriptVariables_at_0x2E0[offsetof(CCObject, scriptVariables) == 0x2E0 ? 1 : -1];
typedef char CCObject_resRef_at_0x3D8[offsetof(CCObject, resRef) == 0x3D8 ? 1 : -1];
typedef char CCObject_room_at_0x41C[offsetof(CCObject, room) == 0x41C ? 1 : -1];
typedef char CCObject_registeredInWorld_at_0x431[offsetof(CCObject, registeredInWorld) == 0x431 ? 1 : -1];
typedef char CCObject_fadeValue_at_0x190[offsetof(CCObject, fadeValue) == 0x190 ? 1 : -1];
typedef char CCObject_animationRequestsLooping_at_0x178[offsetof(CCObject, animationRequestsLooping) == 0x178 ? 1 : -1];
typedef char CCObject_tagText_at_0xB8[offsetof(CCObject, tagText) == 0xB8 ? 1 : -1];
typedef char CCObject_position_at_0x120[offsetof(CCObject, position) == 0x120 ? 1 : -1];
typedef char CCObject_groundVector_at_0x1B0[offsetof(CCObject, groundVector) == 0x1B0 ? 1 : -1];
typedef char CCObject_areaId_at_0x254[offsetof(CCObject, areaId) == 0x254 ? 1 : -1];
typedef char CCObject_aiLevel_at_0x2B0[offsetof(CCObject, aiLevel) == 0x2B0 ? 1 : -1];
typedef char CCObject_plot_at_0x2C4[offsetof(CCObject, plot) == 0x2C4 ? 1 : -1];
typedef char CCObject_previousCommand_at_0x2C8[offsetof(CCObject, previousCommand) == 0x2C8 ? 1 : -1];
typedef char CCObject_size_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];

inline SEffectsHolder *CCObject::AsEffectsHolder()
{
    return static_cast<SEffectsHolder *>(this);
}

inline void CCObject::SetFacingAngle(float angle)
{
    __declspec(align(16)) float v[3];
    float c;
    float s;
    float rad = (float)(-angle * 0.017453279346227646);
    DAO_SinCos(rad, &s, &c);
    v[0] = s;
    v[1] = c;
    v[2] = 0.0f;
    SetOrientation((const __m128 *)v);
}

inline unsigned char CCObject::GetObjectType()
{
    return (unsigned char)(int)GetTypeTag();
}

inline void CCObject::PlayAnimation(unsigned int animId)
{
    Play(animId, 1.0f, -2.0f, 1);
}

inline void CCObject::SetFadeScale(float value)
{
    fadeScale = value;
}

inline void CCObject::ForScript_SetLocName(const LocString &locName)
{
    nameAttribute.Set(locName);
}

inline bool CCObject::IsActive()
{
    return active != 0 && deactivationPending == 0;
}

inline void CCObject::SetAILevel(int level)
{
    aiLevel = level;
}

inline void CCObject::ForScript_SetPlot(unsigned char p)
{
    plot = p;
}

inline void CCObject::ForScript_Engine_SetImmortal(int param_1)
{
    immortal = param_1;
}

inline void CCObject::ForScript_SetGroupId(int param_1)
{
    groupId = param_1;
}

inline AnimBase *CCObject::GetAnimation()
{
    return animBase;
}

inline void CCObject::EndManualPlacement()
{
    this->manualPlacement = 0;
}

inline float CCObject::GetHeight(bool a0)
{
    return 0.0f;
}

inline Math::Vector4f *CCObject::GetStrikePoint(Math::Vector4f *__restrict out, const Math::Vector4f *from)
{
    out->x = position.x;
    out->y = position.y;
    out->z = position.z;
    return out;
}

inline ObjectTimer *CCObject::GetObjectTimer()
{
    return objectTimer;
}

inline unsigned char CCObject::MeleeRingSpot(unsigned int attackerId, Math::Vector4f *out, float space, bool claim,
                                             int flag)
{
    __m128 v = *(__m128 *)&position;
    out->v = v;
    return 1;
}

inline Graphics::IBaseObject *CCObject::GetModelObject()
{
    return GetCurrentModel();
}

inline void CCObject::SetMouseOver(int value)
{
    mouseOver = (unsigned char)value;
    UpdateGlow();
}

inline void CCObject::RunEventScript(int event_id)
{
    RunEventScript(reinterpret_cast<CScriptEvent *&>(event_id));
}

// Free functions defined in CCObject.cpp, declared here once for all users.
namespace Gff4
{
class Template;
} // namespace Gff4

namespace SaveSchema
{
void AddObjectEventScriptField(::Gff4::Template *, void *);
} // namespace SaveSchema

namespace SaveSchema
{
void AddCommandListAndActionQueueFields(::Gff4::Template *, void *);
} // namespace SaveSchema

namespace SaveSchema
{
void AddObjectNameField(::Gff4::Template *, void *);
} // namespace SaveSchema
