#include <stdlib.h>
#include <xmmintrin.h>

namespace Math {
struct __declspec(align(16)) Vector4f {
    float x, y, z, w;
};
}

struct __declspec(align(16)) Quaternion {
    float x, y, z, w;
    Math::Vector4f* GetYAxis(Math::Vector4f* out) const;
};

struct AnimBase {
    Quaternion GetOrientation() const;
};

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

struct CGameObject {
    virtual ~CGameObject();
    int pad04[(0x18 - 4) / 4];
};

namespace SmartData {
struct SmartObject {
    virtual void* GetClassInfo();
    int pad04[(0x58 - 4) / 4];
};
}

struct CCObject : CGameObject, SmartData::SmartObject, SEffectsHolder {
    int pad78[(0x440 - 0x78) / 4];
};

struct CProjectile : CCObject {
    int pad440[(0x46c - 0x440) / 4];
    float modelLength;
    Math::Vector4f ComputeStuckPosition(const Math::Vector4f& hitPoint);
};

// FUNCTION: 0x007E6A80
Math::Vector4f CProjectile::ComputeStuckPosition(const Math::Vector4f& hitPoint)
{
    const float embeddedLength = static_cast<float>(
        0.25 * modelLength + modelLength * ((rand() % 100) / 100.0 * 0.25));
    const float distance = modelLength - embeddedLength;

    Math::Vector4f axisOut;
    const Math::Vector4f* axis = GetAnimation()->GetOrientation().GetYAxis(&axisOut);
    Math::Vector4f scaled;
    scaled.x = axis->x * distance;
    scaled.y = axis->y * distance;
    scaled.z = axis->z * distance;

    Math::Vector4f result;
    *reinterpret_cast<__m128*>(&result) = _mm_add_ps(
        *reinterpret_cast<const __m128*>(&hitPoint), *reinterpret_cast<const __m128*>(&scaled));
    return result;
}
