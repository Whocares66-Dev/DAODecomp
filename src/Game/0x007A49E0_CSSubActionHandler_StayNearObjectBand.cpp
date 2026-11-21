#include "CSubActionController.h"

// Candidate for 0x007A49E0 CSSubActionHandler::StayNearObjectBand.

struct __declspec(align(16)) Vec4f {
    float x;
    float y;
    float z;
    float w;
};

class CDataArrays {
public:
    int GetObject(unsigned int index);
    float GetFloat(unsigned int index);
    int GetFlag(unsigned int index);
};

struct SubAction {
    int pad0[7];
    CDataArrays *arrays;
};

class CCCreature;
class CCArea;
class SubActionProgress;
class CGameObject {
public:
    virtual ~CGameObject();
    virtual void SetId(unsigned int id);
    virtual void vf08();
    virtual void vf0C();
    virtual CCCreature *vf10();
    virtual void vf14();
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void * GetItemContainer();
    virtual void vf38();
    virtual void * AsEffectsHolder();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50();
    virtual void SaveToStruct(void*saveBlock);
    virtual unsigned char LoadPlacementFromStruct(void*gff4Struct, int b);
    virtual bool ReadFields(void* a1, void* a2, void* a3);
    virtual void GetDebugString(void*outString);
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
};

class CCObject : public CGameObject {
public:
    virtual void GetStrikePoint(float *out, int unused);
    virtual void SetFacingAngle(float angle);
    virtual void OnPositionChanged(int a1, int a2);
    virtual void OnOrientationChanged();
    virtual int InMeleeReach(CCCreature *other, Vec4f *param_2);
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
    virtual /*?*/ void GetModelObject(/* signature not read: see the disassembly */);
    virtual void UpdateMovement(float dt);
    virtual void OnAnimationPlayed();
    virtual void ApplyRootMotion(float dt);
    virtual /*?*/ void MoveTo(/* signature not read: see the disassembly */);
    virtual int GetHealth();
    virtual void SetCurrentHealth(int value, int flag);
    virtual /*?*/ void GetMaxHealth(/* signature not read: see the disassembly */);
    virtual void SetMaxHealth(int value);
    virtual /*?*/ void ForScript_SetLocName(/* signature not read: see the disassembly */);
    virtual void SetShownInRoom(unsigned char on);
    virtual unsigned char GetShownInRoom();
    virtual /*?*/ void SetVisible(/* signature not read: see the disassembly */);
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
    virtual bool GetObjectInteractive() const;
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
    int pad4[0x47];
    Vec4f position;
    int AddApproachRangedSubAction(CCObject *owner, unsigned int targetId, int flag, float outerRange, float innerRange, int unused, int front);
};

class CCCreature : public CCObject {
public:
    virtual void SetTag(void*tag);
    virtual void vf1C4();
    virtual void vf1C8();
    virtual void ReleaseAnimationState();
    virtual int IsDead();
};

class CClientExoApp {
public:
    CCObject *GetObjectById(unsigned int id);
};
extern CClientExoApp *g_clientExoApp;

class SubActions {
public:
    static bool __cdecl WithinBand(const Vec4f *a, const Vec4f *b, float p3, float p4);
};

class CSSubActionHandler : public CSubActionController {
public:
    int StayNearObjectBand(SubAction * __restrict subAction, CCObject * __restrict owner);
};

struct __declspec(align(16)) BandState {
    float outerRange;
    float innerRange;
    CCCreature *creature;
    CSSubActionHandler *self;
};

// FUNCTION: 0x007A49E0
int CSSubActionHandler::StayNearObjectBand(SubAction * __restrict subAction, CCObject * __restrict owner)
{
    typedef CCCreature *(__thiscall *CreatureCast)(CCObject *);
    SubAction * __restrict sa = (SubAction * volatile &)subAction;
    BandState s;
    s.self = this;
    s.creature = owner->vf10();
    if (s.creature != 0
        && s.creature->IsDead() != 1) {
        CDataArrays *arrays = sa->arrays;
        unsigned int id = arrays->GetObject(0);
        s.outerRange = arrays->GetFloat(0);
        s.innerRange = arrays->GetFloat(1);
        int flag = arrays->GetFlag(1);
        CCObject *target = g_clientExoApp->GetObjectById(id);
        if (target == 0) {
            return -1;
        }
        const Vec4f *a = &((CCCreature * volatile &)s.creature)->position;
        const Vec4f *b = &target->position;
        if (!SubActions::WithinBand(a, b, s.outerRange, s.innerRange)) {
            ((CCObject *)(CSSubActionHandler * volatile &)s.self)->AddApproachRangedSubAction(owner, id, flag, s.outerRange, s.innerRange, 0, 1);
            return 0;
        }
        return 1;
    }
    return -7;
}
