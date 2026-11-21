// Candidate for 0x007E6B40 CProjectile::BeginCessation.

#include "CGameObject.h"  // verified class header (tools/adopt.py)
namespace std {
struct wstring {
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

struct AnimBase {
    bool HasAnimationById(unsigned int id, std::wstring* name);
    int GetNodeLengthById(unsigned int id);
};

struct TwoDimArrayCache {
    void* GetEntry(unsigned int key);
};

extern TwoDimArrayCache g_projectileCache;

struct CCCreature;
struct Vec4f;

struct CGameEffect;

struct EffectsHolder {
    virtual ~EffectsHolder();
    virtual void vf04();
    virtual void vf08();
    virtual int GetDefaultEffectFlags();
};

struct SEffectsHolder : EffectsHolder {
    virtual void UpdateEffects();
    virtual void ApplyAllEffects(unsigned char);
    virtual void RemoveAllEffects();
    virtual void QueueEffectAnimation(CGameEffect*);
    virtual unsigned int Get() = 0;
    virtual unsigned char GetObjectType() = 0;
    virtual void RunEventScript(int) = 0;
    virtual void* GetObjectTimer() = 0;
    virtual void PlayAnimation(unsigned int);
    virtual void MarkEffectsDirty();
    virtual void SetControllerInteractionCount(int);
    virtual void* CreateVisualForEffect(void*);
    virtual int __stdcall CreateVisual(int, int, int, int, int);
    virtual void RemoveVfx(int, int);
    virtual void ApplyCameraShake(void*);
    virtual void SetAnimationPaused(bool);
    virtual void ApplyDeathEffect();
    virtual void RemoveDeathEffects();
    virtual void SetMovementSpeedMultiplier(float);
    virtual void SetFadeScale(float);
    virtual AnimBase* GetAnimation();

    unsigned char notify;
    unsigned char immediate;
};



namespace SmartData {
struct SmartObject {
    virtual void* GetClassInfo();
    int pad04[(0x58 - 4) / 4];
};
}

struct CCObject : CGameObject, SmartData::SmartObject, SEffectsHolder {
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
    int pad78[(0x440 - 0x78) / 4];
};

struct CProjectile : CCObject {
    int pad440[2];
    int state;            // +0x448
    char pad2[0x47c - 0x44c];
    float cessationLength;  // +0x47c
    char pad3[0x4a4 - 0x480];
    int projectileRow;    // +0x4a4

    void BeginCessation();
};

extern const double DAT_00AE7118;
#pragma float_control(precise, off)

// FUNCTION: 0x007E6B40
void CProjectile::BeginCessation()
{
    AnimBase* anim = GetAnimation();
    bool has;
    {
        std::wstring name(L"");
        has = anim->HasAnimationById(0x1f7, &name);
    }
    if (has) {
        int len = anim->GetNodeLengthById(0x1f7);
        cessationLength = (float)len * DAT_00AE7118;
        Play(0x1f7, 1.0f, -1.0f, 1);
    }
    int row = projectileRow;
    void* entry = g_projectileCache.GetEntry(row);
    if (*((char*)entry + 0x3b) != 0) {
        static float s_minAlphaFadeSeconds = 0.75f;
        const float minimum = s_minAlphaFadeSeconds;
        volatile float fadeSeconds = minimum < (volatile float&)cessationLength ? (volatile float&)cessationLength : minimum;
        cessationLength = fadeSeconds;
    }
    state = 4;
}
