#pragma once
// The real SmartData::Attribute first: CGameObject.h then uses it, not its legacy declaration.
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
#include "Math/Vector4f.h"
#include "ECBase/ECString.h"
#include <stddef.h>
#include <list>
class CCCreature;
class CCArea;
class SubActionProgress;
class CScriptEvent;
class ObjectTimer;
class Command;
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    CCObject(unsigned char objectType, int objectId);              // 0x00699670
    CCObject(const CCObject& other);                               // 0x007515D0
    virtual ~CCObject();                                           // 0x0069A140
    // CGameObject's slots CCObject overrides (CCTrigger's tables, 0x00B1FEF4)
    virtual void SetId(int id);                                    // slot 1, 0x00694CD0
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);  // slot 22, 0x00697B50
    virtual void SaveToStruct(void* saveBlock);                    // slot 21, 0x00697EE0
    virtual int ReadFields(CResGFF* gff, unsigned int* gffStruct, unsigned int flags);  // slot 23, 0x0069AAD0
    virtual void GetDebugString(void* outString);                  // slot 24, 0x00694D10
    // SEffectsHolder's slots CCObject overrides (table at +0x70, 0x00B1FDCC)
    virtual void QueueEffectAnimation(CGameEffect* effect);        // 0x006977C0
    virtual unsigned int Get();                                    // slot 8, 0x00639DA0 (folded: CCParty::GetOwnerId)
    virtual unsigned char GetObjectType();                         // 0x00699F20
    void GetOffscreenIndicatorPosition(int* outX, int* outY);      // 0x006960C0
    virtual void RunEventScript(int event_id);                     // slot 10, 0x0069A130 (through an adjustor{112} thunk)
    virtual void* GetObjectTimer();                                // 0x0069A0C0
    virtual void PlayAnimation(unsigned int animId);               // 0x00699F30
    virtual int CreateVisualForEffect(void* effect);               // slot 15, 0x00695E70 (renamed by addr-lib from StartEffectVfx, 2026-11-24)
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);  // 0x00697830
    virtual void ApplyCameraShake(void* effect);                   // 0x00695FE0
    virtual int GetModelLodLevel();                                // 0x00695DE0
    virtual int IsActive();                                        // 0x00699FA0
    virtual Math::Vector4f* GetStrikePoint(Math::Vector4f* out, int unused);   // slot 29, 0x0069A090
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(void* position, int flag);      // slot 31, 0x00697AE0
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature *other, Math::Vector4f *param_2);
    virtual int LoadFromStruct(void* saveStruct);                  // slot 34, 0x00698ED0
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float *out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual CCArea* GetArea();                                     // slot 40, 0x00695CD0
    CCArea* Area();                                                // 0x00695180: the area object for areaId (non-virtual)
    virtual void RequestAILevelUpdate(int ignored);
    virtual unsigned char IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int GetAnimBaseField_0xBC();
    virtual bool OnAnimationEvent(void*event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void * GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void* data, int b, int c);
    virtual unsigned char OnAnimEventAnimationDone(void*eventRecord);
    virtual bool FadeOutFinishedAnimation(void*event);
    virtual unsigned char OnAnimEventBlendStart(void*eventRecord);
    virtual void PlayImpactSound(int weaponMaterial, int eventId);
    virtual unsigned char RaiseProjectileLaunched(void*eventRecord);
    virtual unsigned char OnAnimEventDetonateEmitter(void*eventRecord);
    virtual unsigned char OnAnimEventGameSpeed(void*eventRecord);
    virtual unsigned char OnAnimEventVFXInstant(void*eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
    virtual void ConsumeAmmunition();
    virtual void SetLocation(CCArea *area, void*position, int flag);
    virtual void RemoveFromArea();
    virtual short GetAction(unsigned int param_1);
    virtual void AddToScene(void*scene);
    virtual void ResetVisualState();
    virtual void* GetModelObject();
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual  void MoveTo(/* signature not read: see the disassembly */);
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth();
    virtual void SetMaxHealth(int value);
    virtual void ForScript_SetLocName(void* locName);
    virtual void SetShownInRoom(unsigned char on);
    virtual unsigned char GetShownInRoom();
    virtual  void SetVisible(/* signature not read: see the disassembly */);
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void SetAILevel(int level);
    virtual void UpdateAILevel();
    virtual void RestoreState() = 0;                               // slot 86
    virtual void Update() = 0;                                     // slot 87
    virtual void AIUpdate(float dt);                               // slot 88
    virtual void ForScript_SetPlot(unsigned char p);
    virtual bool IsImmortal();
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress * GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual int ContainsPoint(const float* point);                 // slot 96
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual void UpdatePlotMarker();
    virtual int IsPickable();                                      // slot 100 (0x0069A020 for both: folded)
    virtual bool IsUsableNow();                                    // slot 101
    virtual void ForScript_DestroyObject(int param_1);
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual bool IsRoomInView();
    virtual void UpdateInteractionMarker(bool force, int unused);
    virtual void SetHighlighted(bool value);
    virtual float GetHeight(int a);
    virtual void SetMouseOver(bool value);
    virtual void SetGlow(int param_1);
    virtual void AppendModelObjects(void*outVector);
    void SetModelRoom();                                           // 0x006951A0
    void UpdateGlow();                                             // 0x006965E0
    int IsEventEnabled(unsigned int key);                          // 0x00698490
    void QueuePlayerCommand(int, int, int);
    std::list<unsigned int>* GetProjectileQueue();                 // 0x006984F0
    void RunEventScript(CScriptEvent*&);
    void ForScript_ClearAllCommands(bool a, bool b);               // 0x0073C930
    void RefreshGroundCache();                                     // 0x006954C0
    void SetPosition(const Math::Vector4f* position, bool force);  // 0x00695540
    void SetOrientation(const __m128* v);                          // 0x00694CE0
    unsigned char IsRootMotionClipHeld();
    int RequestPath(CCCreature* creature, const Math::Vector4f* target, const Math::Vector4f* overrideStart);  // 0x0073EA80
    void ReleaseAnimation();                                       // 0x00752B80
    bool CreateAnimBase(int arg);                                  // 0x00694DB0
    unsigned char IsAnimationLooping(int animId);                  // 0x00695390
    void SetNextAnimation(int animId);                             // 0x006956D0
    int GetNextAnimation();                                        // 0x00695700
    void UpdateRoom();                                             // 0x00695D70
    void ReplayEffectAnimation(unsigned char flag);                // 0x006964D0
    void SetObjectInteractive(unsigned char value);                // 0x0069BA70
    // save-template builders: each adds its fields to a Gff4::Template (the second argument is the registry, unused by most)
    static void __cdecl SaveSchema_ScriptVarTable(void* builder, int unused);     // 0x00695280
    static void __cdecl SaveSchema_IdTagPosition(void* builder, int arg2);        // 0x0069B660
    static void __cdecl SaveSchema_TemplateResRef(void* builder, int unused);     // 0x0069B6A0
    static void __cdecl SaveSchema_Orientation(void* builder, int unused);        // 0x0069B6C0
    static void __cdecl SaveSchema_Active(void* builder, int unused);             // 0x0069B6E0
    char padBases[0xB8 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)];
    ECBase::ECString tagText;     // +0xB8: the tag (SetTag assigns it; the module's named-object map is keyed by it)
    char padD4[0x120 - 0xD4];
    Math::Vector4f position;      // +0x120
    Math::Vector4f orientation;   // +0x130
    char pad_140[0x1B0 - 0x140];
    Math::Vector4f groundVector;  // +0x1B0
    float groundHeight;           // +0x1C0
    char pad_1C4[0x254 - 0x1C4];
    unsigned int areaId;          // +0x254: the area the object is in (the destructor and RemoveFromArea write -1)
    char pad_258[0x2B0 - 0x258];
    int aiLevel;                  // +0x2B0
    int aiLevelLock;              // +0x2B4: 0x00659EC5 (the SetAILevel script command sets it to 1)
    ObjectTimer* objectTimer;     // +0x2B8: 0x00699A9A (CCObject::CCObject allocates it)
    unsigned char destroyable;    // +0x2BC: 0x00699AFD (constructed 1)
    unsigned char destroyRequested;  // +0x2BD: 0x00696A60 (ForScript_DestroyObject returns when set)
    char pad2BE[0x2C0 - 0x2BE];
    int immortal;                 // +0x2C0: 0x00699FE4 (ForScript_Engine_SetImmortal)
    unsigned char plot;           // +0x2C4: 0x00699FD4 (ForScript_SetPlot)
    unsigned char active;         // +0x2C5: 0x00698D02 (SetActive writes it; IsActive reads it)
    unsigned char alwaysVisible;  // +0x2C6: 0x00661C58
    char pad2C7[0x2C8 - 0x2C7];
    Command* previousCommand;     // +0x2C8: 0x0069995E (constructed 0)
    char pad2CC[0x440 - 0x2CC];
};

typedef char CCObject_tagText_at_0xB8[offsetof(CCObject, tagText) == 0xB8 ? 1 : -1];
typedef char CCObject_position_at_0x120[offsetof(CCObject, position) == 0x120 ? 1 : -1];
typedef char CCObject_groundVector_at_0x1B0[offsetof(CCObject, groundVector) == 0x1B0 ? 1 : -1];
typedef char CCObject_areaId_at_0x254[offsetof(CCObject, areaId) == 0x254 ? 1 : -1];
typedef char CCObject_aiLevel_at_0x2B0[offsetof(CCObject, aiLevel) == 0x2B0 ? 1 : -1];
typedef char CCObject_plot_at_0x2C4[offsetof(CCObject, plot) == 0x2C4 ? 1 : -1];
typedef char CCObject_previousCommand_at_0x2C8[offsetof(CCObject, previousCommand) == 0x2C8 ? 1 : -1];
typedef char CCObject_size_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];
