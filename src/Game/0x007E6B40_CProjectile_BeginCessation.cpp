// Candidate for 0x007E6B40 CProjectile::BeginCessation.

#define _HAS_ITERATOR_DEBUGGING 0
#define _SECURE_SCL 0
// Isolate incompatible auxiliary declarations supplied by verified headers.
#define _interlockedbittestandset win_interlockedbittestandset
#define _interlockedbittestandreset win_interlockedbittestandreset
#include <windows.h>
#undef _interlockedbittestandset
#undef _interlockedbittestandreset
#define TwoDimArrayCache ProjectileCacheBase
#include "ProjectileCache.h"
#undef TwoDimArrayCache
#include "CGameObject.h"  // verified class header (tools/adopt.py)
#include <intrin.h>
namespace ServerEffectDeclarations {
#include "SEffectsHolder.h"
}
typedef ServerEffectDeclarations::SEffectsHolder SEffectsHolder;
#include "Gff4/TypeWord.h"
// These independently verified headers also declare their supporting types.
// Keep the alternate effect declarations separate to avoid redefining them.
namespace EffectsHolderDeclarations {
namespace Gff4 { using ::Gff4::TypeWord; }
#include "EffectsHolder.h"
}
#include "TwoDimArrayCache.h"
#include <string>

namespace std {
template<> __declspec(noinline) basic_string<wchar_t>::basic_string(const wchar_t*);
template<> __declspec(noinline) basic_string<wchar_t>::~basic_string();
}

// Integer-backed storage keeps this temporary's original stack protection ABI.
struct AnimationName;
__forceinline void* operator new(size_t, AnimationName* storage) { return storage; }
struct AnimationName {
    int storage[sizeof(std::wstring) / sizeof(int)];
    __forceinline AnimationName(const wchar_t* text) { new (this) std::wstring(text); }
    __forceinline ~AnimationName() { get()->~basic_string(); }
    __forceinline std::wstring* get() { return reinterpret_cast<std::wstring*>(storage); }
};

struct AnimBase {
    bool HasAnimationById(unsigned int id, std::wstring* name);
    int GetNodeLengthById(unsigned int id);
};

extern ProjectileCache g_projectileCache;

struct CCCreature;
struct Vec4f;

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
    AnimBase* anim = reinterpret_cast<AnimBase*>(GetAnimation());
    bool has;
    {
        AnimationName name(L"");
        has = anim->HasAnimationById(0x1f7, name.get());
    }
    if (has) {
        int len = anim->GetNodeLengthById(0x1f7);
        cessationLength = (float)len * DAT_00AE7118;
        Play(0x1f7, 1.0f, -1.0f, 1);
    }
    int row = projectileRow;
    ProjectileCache::ProjectileEntry* entry = static_cast<ProjectileCache::ProjectileEntry*>(reinterpret_cast<TwoDimArrayCache*>(&g_projectileCache)->GetEntry(row));
    if (entry->alphaFade) {
        static float s_minAlphaFadeSeconds = 0.75f;
        const float minimum = s_minAlphaFadeSeconds;
        volatile float fadeSeconds = minimum < (volatile float&)cessationLength ? (volatile float&)cessationLength : minimum;
        cessationLength = fadeSeconds;
    }
    state = 4;
}
