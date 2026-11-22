#include <xmmintrin.h>
#include "SEffectsHolder.h"
// FromHomogeneous is an out-of-line Vector3 member not yet declared in
// Quaternion.h. Supply only its prototype until the shared header gains it.
#define NormalizedOrXAxis(out, in) NormalizedOrXAxis(out, in); void* FromHomogeneous(void*)
#include "Quaternion.h"
#undef NormalizedOrXAxis

namespace std {
class wstring {
public:
    wstring(const wchar_t* s);
    ~wstring();
    int pad[7];
};
}

struct __declspec(align(16)) Vector4Scratch { Math::Vector4f value; Vector4Scratch() {} };

__forceinline Math::Vector4f Subtract(const Math::Vector4f& a, const Math::Vector4f& b) {
    Math::Vector4f result;
    *(__m128*)&result = _mm_sub_ps(*(__m128*)&a, *(__m128*)&b);
    return result;
}
__forceinline void* operator new(unsigned int, Math::Vector4f* storage) { return storage; }

// Generic stand-in for the objects reached through vtables in this function.
struct Obj {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08(void*);
    virtual void vf0C();
    virtual void* vf10(void* a);
    virtual void vf14(void*);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void* vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void* vf4C();
    virtual void vf50();
    virtual void vf54();
    virtual void vf58();
    virtual void vf5C();
    virtual void* vf60();
    virtual void vf64();
    virtual void vf68();
    virtual void vf6C();
    virtual void vf70();
    virtual void vf74();
    virtual void vf78();
    virtual void vf7C();
    virtual void vf80();
    virtual void vf84();
    virtual void vf88();
    virtual void vf8C();
    virtual void vf90();
    virtual void vf94();
    virtual void vf98();
    virtual void vf9C();
    virtual void vfA0();
    virtual void vfA4();
    virtual void vfA8();
    virtual void vfAC();
    virtual void vfB0();
    virtual void vfB4();
    virtual void vfB8();
    virtual void vfBC();
    virtual void vfC0();
    virtual void vfC4();
    virtual void vfC8();
    virtual void vfCC();
    virtual void vfD0();
    virtual void vfD4();
    virtual void vfD8();
    virtual void vfDC();
    virtual void vfE0();
    virtual void vfE4();
    virtual void vfE8();
    virtual void vfEC();
    virtual bool vfF0(void*, void*, void*, void*, void*);
};

class CProjectile {
public:
    char pad0[0x70];
    char pad1[0x120 - 0x70];
    Math::Vector4f position;
    char pad2[0x441 - 0x130];
    bool stuckInTarget;

    int GetTargetHookNode();
    void* GetAttackRecord();
    Math::Vector4f GetDestination();
    void StickInTarget(void* hitObject);
};

struct AnimBase { void* GetOrientation(void*); };
__forceinline void AssignRotation(Quaternion& out, const Quaternion& q) { out.x=q.x; out.y=q.y; out.z=q.z; out.w=q.w; }
__forceinline void AssignOffset(Math::Vector4f& out, const Vector3& p) { *(Vector3*)&out=p; out.w=1; }

// FUNCTION: 0x007E79D0
void CProjectile::StickInTarget(void* hitObject)
{
    static const wchar_t* s_spawnHookNodeName = L"spawn";
    static const wchar_t* s_impactHookNodeName = L"impact";
    __declspec(align(16)) struct { float x,y,z,w; int pad[3]; Quaternion rotation; void* hook; } attachment;
    Obj* target = (Obj*)GetTargetHookNode();
    if (!target) return;
    AnimBase* a = (AnimBase*)((SEffectsHolder*)((char*)hitObject + 0x70))->GetAnimation();
    AnimBase* b = (AnimBase*)((SEffectsHolder*)((char*)this + 0x70))->GetAnimation();
    Obj* first = *(Obj**)(*(char**)((char*)a + 0x18) + 4);
    void* hook = first->vf4C();
    Obj* model = *(Obj**)(*(char**)((char*)b + 0x18) + 4);
    attachment.hook = hook;
    if (!model) return;
    Math::Vector4f& offset = *(Math::Vector4f*)&attachment.x;
    Quaternion& rotation = attachment.rotation;
    offset.x=0.0f; offset.y=0.0f; offset.z=0.0f; offset.w=1.0f;
    rotation.x=0.0f; rotation.y=0.0f; rotation.z=0.0f; rotation.w=1.0f;
    Obj* spawn;
    { std::wstring name(s_spawnHookNodeName); spawn = (Obj*)((Obj*)model->vf4C())->vf10(&name); }
    Obj* impact;
    { std::wstring name(s_impactHookNodeName); impact = (Obj*)((Obj*)model->vf4C())->vf10(&name); }
    if (spawn && impact) {
        __declspec(align(16)) struct { Math::Vector4f impact, spawn; } positions;
        Math::Vector4f& spawnPos = positions.spawn;
        Math::Vector4f& impactPos = positions.impact;
        spawnPos.x=0.0f; spawnPos.y=0.0f; spawnPos.z=0.0f; spawnPos.w=1.0f;
        impactPos.x=0.0f; impactPos.y=0.0f; impactPos.z=0.0f; impactPos.w=1.0f;
        spawn->vf08(&spawnPos);
        impact->vf08(&impactPos);
        Quaternion inverse(0,0,0,1);
        target->vf14(&inverse);
        Quaternion orientation;
        b->GetOrientation(&orientation);
        inverse.x = -inverse.x; inverse.y = -inverse.y; inverse.z = -inverse.z;

        struct __declspec(align(16)) { Vector3 value; float w; } direction;
        Vector3& v = direction.value;
        v.FromHomogeneous(Math::Vector4f::SubHomogeneous(&Vector4Scratch().value, &spawnPos, &impactPos));
        int type = *(int*)GetAttackRecord();
        if (type == 5 || type == 3) {
            *(__m128*)&v = *(__m128*)&Subtract(position, GetDestination());
        }
        AssignOffset(offset, *Quaternion::RotateVector(&Vector3(), &inverse, &v));
        AssignRotation(rotation, Quaternion::Multiply(inverse, orientation));
    }
    stuckInTarget = model->vfF0(attachment.hook, target, target->vf28(), &offset, &rotation);
}
