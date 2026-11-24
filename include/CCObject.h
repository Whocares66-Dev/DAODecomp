#pragma once
// The real SmartData::Attribute first: CGameObject.h then uses it, not its legacy declaration.
#include "SmartData/SmartObject.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
#include "Math/Vector4f.h"
#include <stddef.h>
#include <list>
class CCCreature;
class CCArea;
class SubActionProgress;
class CScriptEvent;
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void GetStrikePoint(float *out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature *other, Math::Vector4f *param_2);
    virtual void LoadFromStruct(void*gff4Struct);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float *out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual int GetArea();
    virtual void RequestAILevelUpdate(int ignored);
    virtual unsigned char IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int GetAnimBaseField_0xBC();
    virtual bool OnAnimationEvent(void*event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void * GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void*data, int b, int c);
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
    virtual  void GetModelObject(/* signature not read: see the disassembly */);
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual  void MoveTo(/* signature not read: see the disassembly */);
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual  void GetMaxHealth(/* signature not read: see the disassembly */);
    virtual void SetMaxHealth(int value);
    virtual  void ForScript_SetLocName(/* signature not read: see the disassembly */);
    virtual void SetShownInRoom(unsigned char on);
    virtual unsigned char GetShownInRoom();
    virtual  void SetVisible(/* signature not read: see the disassembly */);
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void SetAILevel(int level);
    virtual void UpdateAILevel();
    virtual int RestoreState() = 0;
    virtual int Update() = 0;
    virtual int AIUpdate(float arg);
    virtual void ForScript_SetPlot(unsigned char p);
    virtual bool IsImmortal();
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress * GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void*otherObject, unsigned char runNow);
    virtual int ContainsPoint(void* point);
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual void UpdatePlotMarker();
    virtual bool GetObjectInteractive();
    virtual void vf194();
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
    // SEffectsHolder's pure slots 8-11, filled by CCObject (its table at +0x70, e.g. CProjectile's 0x00B23A8C):
    // overrides, no new primary slots.
    virtual unsigned int Get();                   // 0x00639DA0 (folded: CCParty::GetOwnerId)
    virtual unsigned char GetObjectType();        // 0x00699F20
    virtual void RunEventScript(int eventId);     // 0x0069A130 (through an adjustor{112} thunk)
    virtual void* GetObjectTimer();               // 0x0069A0C0
    void QueuePlayerCommand(int, int, int);
    std::list<unsigned int>* GetProjectileQueue();                 // 0x006984F0
    void RunEventScript(CScriptEvent*&);
    void RefreshGroundCache();                                     // 0x006954C0
    void SetPosition(const Math::Vector4f* position, bool force);  // 0x00695540
    void SetOrientation(const __m128* v);                          // 0x00694CE0
    unsigned char IsRootMotionClipHeld();
    int RequestPath(CCCreature* creature, const Math::Vector4f* target, const Math::Vector4f* overrideStart);  // 0x0073EA80
    char padBases[0x120 - sizeof(CGameObject) - sizeof(SmartData::SmartObject) - sizeof(SEffectsHolder)];
    Math::Vector4f position;      // +0x120
    Math::Vector4f orientation;   // +0x130
    char pad_140[0x1B0 - 0x140];
    Math::Vector4f groundVector;  // +0x1B0
    float groundHeight;           // +0x1C0
    char pad_1C4[0x2B0 - 0x1C4];
    int aiLevel;                  // +0x2B0
    char pad2B4[0x440 - 0x2b4];
};

typedef char CCObject_position_at_0x120[offsetof(CCObject, position) == 0x120 ? 1 : -1];
typedef char CCObject_groundVector_at_0x1B0[offsetof(CCObject, groundVector) == 0x1B0 ? 1 : -1];
typedef char CCObject_aiLevel_at_0x2B0[offsetof(CCObject, aiLevel) == 0x2B0 ? 1 : -1];
typedef char CCObject_size_0x440[sizeof(CCObject) == 0x440 ? 1 : -1];
