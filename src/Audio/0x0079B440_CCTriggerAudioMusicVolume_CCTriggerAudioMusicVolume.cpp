#include "Messages/MessageObserver.h"
// The member-map vtable inherits concrete implementations of these two
// functions from IAttribute. The shared header marks both slots pure.
#define HasMember(id) HasMember(id); static const int hasMemberPureSpecifier
#define GetMemberId(name) GetMemberId(name); static const int getMemberIdPureSpecifier
#include "SmartData/IAttribute.h"
#undef GetMemberId
#undef HasMember
#include "CGameObject.h"

// Isolate the incompatible helper declarations carried by these headers.
#define MessageReceiver StandaloneMessageReceiver
#include "Messages/MessageReceiver.h"
#undef MessageReceiver

#define std ObservableContainers
#define Observer ObservableObserver
#include "Messages/Observable.h"
#undef Observer
#undef std

#define std ObserverContainers
#define Observable ObservedObservable
#define Observer StandaloneObserver
#include "Messages/Observer.h"
#undef Observer
#undef Observable
#undef std

#define std EffectContainers
#define Stub EffectListBase
// CCObject implements effects slot 15 as StartEffectVfx.
#define CreateVisualForEffect StartEffectVfx
#include "SEffectsHolder.h"
#undef CreateVisualForEffect
#undef Stub
#undef std

namespace ECBase { template<class T> class ECHashParams {}; template<class K, class V, class P> class ECHashMap {}; }
namespace SmartData {
class NamedMemberLookup; class InternalStorage; class ObserverNotification;
typedef ECBase::ECHashMap<unsigned int, IAttribute*, ECBase::ECHashParams<unsigned int> > MemberMap;
template<> class Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification>
    : public IAttribute, public Messages::Observable {
public:
    virtual void* FindMember(unsigned int token);
    virtual void AddMember(unsigned int key, void* value);
    virtual void RemoveMember(unsigned int key);
    virtual unsigned char SetMemberName(void* name, unsigned int key);
    virtual void* GetMemberName(unsigned int key);
    virtual void vf20();
    virtual void NotifyObservers();
    virtual void SetFromText(void* text);
    virtual void* GetTextInto(void* outText);
    virtual void* GetText(void* out);
    virtual double GetNumber();
    virtual int* GetTypeTag();
    virtual bool SetFromAttribute(void* other);
    virtual void* CreateMemberIterator();
    char memberData[0x30];
};
class SmartObject : public Messages::MessageObserver, public Attribute<MemberMap, NamedMemberLookup, InternalStorage, ObserverNotification> {
public:
    virtual void* GetOwner();
    virtual Messages::ClassInfo* GetClassInfo();
    virtual void* Clone();
    virtual void* RegisterClass();
};
}

class CCCreature;
class CCArea;
class Vec4f;
class SubActionProgress;
namespace Math { class Vector3f; }
class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void SetId(int unique);
    virtual int vf18();
    virtual void* AsEffectsHolder();
    virtual unsigned char LoadPlacementFromStruct(void* gff4Struct, int b);
    virtual void GetDebugString(void* outName);
    virtual void GetStrikePoint(Math::Vector3f* __restrict out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature* other, Vec4f* param_2);
    virtual int LoadFromStruct(void* blockRef);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual int ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float* out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual int GetArea();
    virtual void RequestAILevelUpdate(int ignored);
    virtual unsigned char IsInChunkedArea();
    virtual void UpdateControlledRoom();
    virtual void Play(int animId, float speed, float blend, unsigned char flag);
    virtual int GetAnimBaseField_0xBC();
    virtual bool OnAnimationEvent(void* event, bool skip);
    virtual void vfBC();
    virtual void vfC0();
    virtual void* GetObjectById(unsigned int objectId);
    virtual void EventHandler(int event, int a, void* data, int b, int c);
    virtual unsigned char OnAnimEventAnimationDone(void* eventRecord);
    virtual bool FadeOutFinishedAnimation(void* event);
    virtual unsigned char OnAnimEventBlendStart(void* eventRecord);
    virtual void PlayImpactSound(int weaponMaterial, int eventId);
    virtual unsigned char RaiseProjectileLaunched(void* eventRecord);
    virtual unsigned char OnAnimEventDetonateEmitter(void* eventRecord);
    virtual unsigned char OnAnimEventGameSpeed(void* eventRecord);
    virtual unsigned char OnAnimEventVFXInstant(void* eventRecord);
    virtual void OnCommandStarted(int commandType);
    virtual void OnAnimEventProjectileLoad();
    virtual void ConsumeAmmunition();
    virtual void SetLocation(CCArea* area, void* position, int flag);
    virtual void RemoveFromArea();
    virtual short GetAction(unsigned int param_1);
    virtual void AddToScene(void* scene);
    virtual void ResetVisualState();
    virtual void GetModelObject();
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual void MoveTo();
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual int GetMaxHealth();
    virtual void SetMaxHealth(int value);
    virtual void ForScript_SetLocName(void* value);
    virtual void SetShownInRoom(unsigned char on);
    virtual bool GetShownInRoom();
    virtual void SetVisible(bool show);
    virtual void SetActive(unsigned char active);
    virtual unsigned char SetModelLodLevel(int level);
    virtual void SetModelLodMask(unsigned int mask);
    virtual void UpdateModelLoads();
    virtual void SetAILevel(int level);
    virtual void UpdateAILevel();
    virtual void RestoreState();
    virtual void Update();
    virtual void AIUpdate(float arg);
    virtual void ForScript_SetPlot(unsigned char p);
    virtual int IsImmortal();
    virtual void ForScript_Engine_SetImmortal(int param_1);
    virtual void ForScript_SetGroupId(int param_1);
    virtual SubActionProgress* GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(bool entering, int a2, unsigned int creatureId, void* a4, bool a5);
    virtual int ContainsPoint(const float* point);
    virtual void SetPlotDestination(bool value);
    virtual void SetPlotGiver(bool flag);
    virtual void UpdatePlotMarker();
    virtual bool GetObjectInteractive();
    virtual bool GetObjectInteractive() const;
    virtual void ForScript_DestroyObject(int param_1);
    virtual bool CanGlow();
    virtual bool IsWithinCameraRange();
    virtual bool IsRoomInView() const;
    virtual void UpdateInteractionMarker(bool force, int unused);
    virtual void SetHighlighted(bool value);
    virtual float GetHeight(int a0);
    virtual void SetMouseOver(bool value);
    virtual void SetGlow(int param_1);
    virtual void AppendModelObjects(std::vector<unsigned int>* outVector);
    virtual void QueueEffectAnimation(CGameEffect* param_2);
    virtual unsigned int Get();
    virtual unsigned char GetObjectType();
    virtual void RunEventScript(int event_id);
    virtual void* GetObjectTimer();
    virtual void PlayAnimation(unsigned int animId);
    virtual int StartEffectVfx(void* effect);
    virtual int CreateVisual(int a0, int a1, int a2, int a3, int a4);
    virtual void RemoveVfx(int handle, int immediate);
    virtual void ApplyCameraShake(void* effect);
    virtual void SetAnimationPaused(unsigned char paused);
    virtual void SetFadeScale(float value);
    virtual int GetAnimation();
    virtual int GetModelLodLevel();
    virtual unsigned char IsNotDeathblowing();
    virtual int IsActive();
    char objectData[0x3D0 - sizeof(SEffectsHolder)];
};

class CCTrigger : public CCObject {
public:
    virtual int vf28();
    virtual void SetLocation(CCArea* area, void* position, int flag);
    virtual void RemoveFromArea();
    virtual void RestoreState();
    virtual void Update();
    virtual void RaiseEnterOrExitEvent(bool entering, int a2, unsigned int creatureId, void* a4, bool a5);
    virtual int ContainsPoint(const float* point);
    virtual int Load();
    virtual int LoadTemplate(void* templateStruct, bool flag, int unused);
    virtual int GetDataClass();
    virtual void vf1CC();
    virtual void vf1D0();
    virtual void vf1D4();
    virtual void vf1D8();
    virtual void vf1DC();
    virtual void vf1E0();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    CCTrigger();
    int pad[0xD0 / 4];
};

class CCTriggerAudioMusicVolume : public CCTrigger {
public:
    CCTriggerAudioMusicVolume();
    virtual ~CCTriggerAudioMusicVolume();
    virtual void SaveToStruct(void* blockRef);
    virtual int ReadFields(void* gff, void* gffStruct, void* mode);
    virtual int LoadFromStruct(void* blockRef);
    virtual int Load();
    virtual int GetDataClass();
    virtual void vf1CC();
    virtual void vf1DC();
    virtual void OnEnter(bool controlled);
    virtual void OnExit(bool controlled);
    int unk510;
    int unk514;
    float unk518;
    float unk51C;
    unsigned char unk520;
};

// FUNCTION: 0x0079B440
CCTriggerAudioMusicVolume::CCTriggerAudioMusicVolume()
{
    unk518 = 0.0f;
    unk510 = 0;
    unk51C = 0.0f;
    unk514 = 0;
    unk520 = 0;
}
