#include "SmartData/Attribute.h"
#include "CGameObject.h"
#include "SEffectsHolder.h"
// The two effect headers currently carry overlapping helper declarations.
// Keep the standalone holder interface in its own scope until they are unified.
#include "Gff4/TypeWord.h"
namespace StandaloneEffects {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
namespace Math { struct Vector4f; }

class CCArea;
class CCCreature;
class SubActionProgress;
struct Vec4f;
typedef unsigned int ObjectId;

namespace SmartData {
class SmartObject {
public:
    virtual void* GetClassInfo();
    char pad4[0x58 - 4];
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    int unk0;
    T* first;
    T* last;
    T* endOfStorage;
    int FindOrAppend(const T& value);
};
}

// Core's vector algorithms use ECX for the vector and the stack for the key reference.
template<class T> struct StackReference {
    const T& value;
};

template<class T> __forceinline StackReference<T> StackRef(const T& value)
{
    StackReference<T> ref = {value};
    return ref;
}

namespace Core {
template<class T> bool __fastcall VectorContains(const ECBase::ECDynArray<T>& values, StackReference<T> key);
template<class T> void __fastcall VectorRemoveValue(ECBase::ECDynArray<T>& values, StackReference<T> key);
}

class CCObject : public CGameObject, public SmartData::SmartObject, public SEffectsHolder {
public:
    virtual void GetStrikePoint(float* out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature* other, Vec4f* param_2);
    virtual void LoadFromStruct(void* gff4Struct);
    virtual void RemoveVisualEffects();
    virtual void vf90();
    virtual bool ShouldShowInteractiveEffect();
    virtual unsigned char MeleeRingSpot(int a, float* out, int c, int d, int e);
    virtual float PersonalSpace();
    virtual CCArea* GetArea();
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
    virtual void GetModelObject(/* signature not read: see the disassembly*/);
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual void MoveTo(/* signature not read: see the disassembly*/);
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual void GetMaxHealth(/* signature not read: see the disassembly*/);
    virtual void SetMaxHealth(int value);
    virtual void ForScript_SetLocName(/* signature not read: see the disassembly*/);
    virtual void SetShownInRoom(unsigned char on);
    virtual unsigned char GetShownInRoom();
    virtual void SetVisible(/* signature not read: see the disassembly*/);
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
    virtual SubActionProgress* GetOrCreateSubActionProgress();
    virtual void EndManualPlacement();
    virtual void RaiseEnterOrExitEvent(unsigned char enter, int a, int b, void* otherObject, unsigned char runNow);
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
    virtual void AppendModelObjects(void* outVector);

    char pad78[0x118 - 0x78];
    ObjectId attachedToId;
    char pad11C[0x440 - 0x11c];
    void SetPosition(const Math::Vector4f* position, bool force);
};

class CCCreature : public CCObject {
public:
    virtual void SetTag(void* tag);
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void ReleaseAnimationState();
    virtual int IsDead();

    char pad440[0xba8 - 0x440];
    ECBase::ECDynArray<ObjectId> triggerSet;
};

class CClientExoApp {
public:
    CCCreature* GetCreatureById(ObjectId id);
};
extern CClientExoApp* g_clientExoApp;

class CCAreaOfEffectObject : public CCObject {
public:
    void ExitListedCreatures(int unused);
    void ScanCreatures(const Math::Vector4f* from, const Math::Vector4f* to);
    void ReattachToOwner(CCArea* area, const Math::Vector4f* position);
};

// FUNCTION: 0x007E5D80
void CCAreaOfEffectObject::ReattachToOwner(CCArea* area, const Math::Vector4f* position)
{
    CClientExoApp* app = g_clientExoApp;
    ObjectId ownerId = attachedToId;
    CCCreature* owner = app->GetCreatureById(ownerId);
    if (!owner || GetArea() != area)
        return;

    if (Core::VectorContains(owner->triggerSet, StackRef((ObjectId)CGameObject_data.Get())) ||
        !(unsigned char)owner->IsActive() || owner->IsDead()) {
        Core::VectorRemoveValue(owner->triggerSet, StackRef((ObjectId)CGameObject_data.Get()));
    }

    ExitListedCreatures(0);
    SetPosition(position, false);
    owner->triggerSet.FindOrAppend((ObjectId)CGameObject_data.Get());
    ScanCreatures(0, 0);
}
