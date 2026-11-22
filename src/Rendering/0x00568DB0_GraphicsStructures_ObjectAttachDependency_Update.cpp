// 0x004CC020: a second copy of Math::Vector4f::UnitW (the address library lists both under that name; the
// checker binds one symbol to one address, so this one is named by its address)
#include "Math/VectorUA4f.h"  // verified class header (tools/adopt.py)
// ObjectNode.h carries its own versions of the three math types.
#define Vector3 ObjectNodeVector3
#define Vector4f ObjectNodeVector4f
#define Quaternion ObjectNodeQuaternion
#include "GraphicsStructures/ObjectNode.h"  // verified class header (tools/adopt.py)
#undef Quaternion
#undef Vector4f
#undef Vector3
#define Vector4f QuaternionVector4f
#include "Quaternion.h"  // verified class header (tools/adopt.py)
#undef Vector4f
void* FUN_004CC020();
namespace Math {
// The attachment code uses two additional operations on this vector layout.
struct Vector4f : QuaternionVector4f {
    static void* UnitW();
    void* AddHomogeneous(void* other);
};
}
namespace GraphicsStructures {
class ObjectPlaceable {
public:
    virtual ~ObjectPlaceable();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void SetPlace(void* p);
    virtual void vf14();
    virtual void vf18();
    virtual void SetOrientation(void* q);
};

class ObjectChild {
public:
    char pad0[8];
    ObjectPlaceable placeable;
};

class ObjectAttachDependency {
public:
    virtual ~ObjectAttachDependency();
    virtual void GetMemoryFootprint(unsigned int* total, unsigned int* other);
    virtual void RemoveFromFollower();
    virtual void SetTarget(void* target);
    virtual bool Update();
    virtual void vf14();
    virtual void vf18();
    virtual void OnAttached();
    virtual void OnDetached();

    void* target;
    ObjectNode* targetNode;
    char pad1[0x1c];
    bool appliedThisFrame;
    ObjectChild* child;
    Vec4 offsetTranslation;
    Quaternion offsetRotation;
};
}

// FUNCTION: 0x00568DB0
bool GraphicsStructures::ObjectAttachDependency::Update()
{
    if (appliedThisFrame) {
        return true;
    }
    appliedThisFrame = true;
    if (targetNode == 0) {
        return false;
    }
    __declspec(align(16)) Vec4 pos = { 0.0f, 0.0f, 0.0f, 1.0f };
    __declspec(align(16)) Quaternion rot(0.0f, 0.0f, 0.0f, 1.0f);
    // This caller consumes AL from the slot declared void in ObjectNode.h.
    typedef bool (__thiscall *UpdateTransforms)(ObjectNode*);
    bool r = (*reinterpret_cast<UpdateTransforms**>(targetNode))[6](targetNode);
    targetNode->GetWorldTranslation(&pos.x);
    targetNode->GetWorldRotation(&rot.x);
    if (Math::VectorUA4f::NotEqualsHomogeneous(&offsetTranslation, Math::Vector4f::UnitW())) {
        __declspec(align(16)) Vec4 out;
        if (Math::VectorUA4f::NotEquals4(&rot.x, (float*)FUN_004CC020())) {
            reinterpret_cast<Math::Vector4f&>(pos).AddHomogeneous(Quaternion::RotateVector4(&out, &rot, &offsetTranslation));
        } else {
            reinterpret_cast<Math::Vector4f&>(pos).AddHomogeneous(&offsetTranslation);
        }
    }
    if (Math::VectorUA4f::NotEquals4(&offsetRotation.x, (float*)FUN_004CC020())) {
        rot = Quaternion::Multiply(rot, offsetRotation);
    }
    child->placeable.SetPlace(&pos);
    child->placeable.SetOrientation(&rot);
    return r;
}
