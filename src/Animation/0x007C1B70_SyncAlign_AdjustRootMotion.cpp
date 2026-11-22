// Quaternion.h lacks Vector3::ToAngle and the noalias declaration of SubHomogeneous.
#include <Graphics/IAnimatableNode.h>
#include <xmmintrin.h>

struct Vector3 {
    float x, y, z;
    static float ToAngle(const Vector3& direction);
};

namespace Math {
class Vector4f {
public:
    float x, y, z, w;

    __declspec(noalias) static Vector4f* __cdecl SubHomogeneous(
        Vector4f* out, const Vector4f* a, const Vector4f* b);
};
}

class Quaternion {
public:
    float x, y, z, w;

    Quaternion(float x, float y, float z, float w) : x(x), y(y), z(z), w(w) {}
    __forceinline Quaternion& operator=(const Quaternion& other) {
        x = other.x;
        y = other.y;
        z = other.z;
        w = other.w;
        return *this;
    }

    static Quaternion* FromYawPitchRoll(Quaternion* __restrict out, float yaw, float pitch, float roll);
    static float Yaw(Quaternion* rotation);
};

class AnimCtl {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual void vf18(); virtual void vf19(); virtual void vf1A(); virtual void vf1B();
    virtual void vf1C(); virtual void vf1D(); virtual void vf1E();
    virtual Graphics::IAnimatableNode* vf1F(int);
};
struct AnimLink { int unk0; AnimCtl* ctl; };
struct AnimNode { int pad0[6]; AnimLink* link; };
class CCAnimBase {
public:
    virtual void vf00(); virtual void vf01(); virtual void vf02(); virtual void vf03();
    virtual void vf04(); virtual void vf05(); virtual void vf06(); virtual void vf07();
    virtual void vf08(); virtual void vf09(); virtual void vf0A(); virtual void vf0B();
    virtual void vf0C(); virtual void vf0D(); virtual void vf0E(); virtual void vf0F();
    virtual void vf10(); virtual void vf11(); virtual void vf12(); virtual void vf13();
    virtual void vf14(); virtual void vf15(); virtual void vf16(); virtual void vf17();
    virtual AnimNode* GetAnimation();
};

class CCCreature {
public:
    char pad0[0x70];
    CCAnimBase animIface;
    char pad74[0x130 - 0x74];
    Vector3 unk130;
};

struct SyncRecord {
    CCCreature* partner;
    Graphics::IAnimatableNode* partnerNode;
    Graphics::IAnimatableNode* ownRootNode;
    float rate;
    unsigned char atGoal, useNodes;
    short unk12;
    float dwarfOffset;
};

class SyncAlign {
public:
    void AdjustRootMotion(float dt, Math::Vector4f* pos, Quaternion* rot,
                          Math::Vector4f* outPos, Quaternion* outRot);
    unsigned char StepToGoal(float dt, Math::Vector4f* pos, Quaternion* rot,
                             Math::Vector4f* goalPos, Quaternion* goalRot, float rateScale,
                             Math::Vector4f* outPos, Quaternion* outRot);

    int partnerId, followerId;
    CCCreature* owner;
    SyncRecord* record;
};

static __forceinline void CopyVector(Math::Vector4f& dst, const Math::Vector4f& src)
{
    if (&dst != &src)
        dst = src;
}

static __forceinline void SetIdentity(Math::Vector4f& value)
{
    value.x = 0.0f;
    value.y = 0.0f;
    value.z = 0.0f;
    value.w = 1.0f;
}

// FUNCTION: 0x007C1B70
void SyncAlign::AdjustRootMotion(float dt, Math::Vector4f* pos, Quaternion* inputRotation,
                                 Math::Vector4f* outPos, Quaternion* outputRotation)
{
    Quaternion* outRotation = outputRotation;
    Quaternion* rotation = inputRotation;
    Math::Vector4f* position = pos;
    Math::Vector4f* outPosition = outPos;
    AnimNode* anim = record->partner->animIface.GetAnimation();
    record->partnerNode = anim->link->ctl->vf1F(3);

    __declspec(align(16)) Math::Vector4f work;
    __declspec(align(16)) Math::Vector4f nodeTransform;
    Math::Vector4f difference;
    Math::Vector4f partnerPos;
    Quaternion goalRot(0.0f, 0.0f, 0.0f, 1.0f);
    SyncRecord* rec = record;

    if (!rec->useNodes) {
        const Vector3& forward = rec->partner->unk130;
        work.x = forward.x;
        work.y = forward.y;
        work.z = forward.z;
        difference.x = -work.x;
        difference.y = -work.y;
        difference.z = -work.z;
        goalRot = *Quaternion::FromYawPitchRoll(reinterpret_cast<Quaternion*>(&partnerPos),
            Vector3::ToAngle(reinterpret_cast<const Vector3&>(difference)), 0.0f, 0.0f);
    } else {
        SetIdentity(nodeTransform);
        record->partnerNode->GetWorldRotation(&nodeTransform.x);
        SetIdentity(work);
        record->ownRootNode->GetWorldRotation(&work.x);

        float ownYaw = Quaternion::Yaw(reinterpret_cast<Quaternion*>(&work));
        float delta = static_cast<double>(ownYaw) - Quaternion::Yaw(rotation);
        float yaw = Quaternion::Yaw(reinterpret_cast<Quaternion*>(&nodeTransform)) - delta;
        goalRot = *Quaternion::FromYawPitchRoll(reinterpret_cast<Quaternion*>(&difference),
                                                yaw, 0.0f, 0.0f);
    }

    Math::Vector4f goalPos;
    SetIdentity(goalPos);
    SetIdentity(partnerPos);
    record->partnerNode->GetWorldTranslation(&partnerPos.x);
    SetIdentity(nodeTransform);
    record->ownRootNode->GetWorldTranslation(&nodeTransform.x);

    Math::Vector4f::SubHomogeneous(&difference, &nodeTransform, position);
    float offset = record->dwarfOffset;
    work.x = difference.x;
    work.y = difference.y;
    work.z = difference.z;
    work.w = difference.w;

    __declspec(align(16)) Math::Vector4f scale;
    scale.x = offset;
    scale.y = offset;
    scale.z = offset;
    scale.w = 1.0f;
    _mm_store_ps(&work.x, _mm_mul_ps(_mm_load_ps(&work.x), _mm_load_ps(&scale.x)));
    CopyVector(goalPos, *Math::Vector4f::SubHomogeneous(&scale, &partnerPos, &work));

    if (record->atGoal) {
        CopyVector(*outPosition, goalPos);
        *outRotation = goalRot;
        return;
    }
    record->atGoal = StepToGoal(dt, position, rotation, &goalPos, &goalRot, 1.0f,
                                outPosition, outRotation);
}
