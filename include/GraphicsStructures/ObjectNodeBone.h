#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Math/Vector4f.h"
#include "Graphics/IAnimatableNode.h"
#include "Graphics/IMemoryFootprint.h"
#include "Physics/ISimulatableNode.h"
#include <xmmintrin.h>

#include "FacialAnimation/IFaceAnimatableNode.h"
namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    union { float m[16]; struct { float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23,m30,m31,m32,m33; }; };
    static void FromQuaternionTranslation(Matrix4x4f*, const void*, const void*);
    static Matrix4x4f* Multiply(Matrix4x4f*, const Matrix4x4f*, const Matrix4x4f*);
    Matrix4x4f* InverseRigid(Matrix4x4f*);
};

}
namespace Core { class VectorBase { public: int unk0[4]; void GetVectorRange(void**, void**); }; }
namespace GraphicsStructures {
class ObjectNodeBone : public ObjectNode {
public:
    virtual void GetKind();
    virtual void UpdateWorldTransform(int, int, int);
    virtual void UpdateBindPose(void*);

    virtual void GetMemoryFootprint(int*, int*);
    __forceinline ObjectNodeBone(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
    // The checked entry point takes the destination on the stack and permits null.
    static void* ConstructAt(void* where, void* owner, void* blueprint);
    union { Math::Matrix4x4f bindInverse; Math::Matrix4x4f unk180; };
    Math::Matrix4x4f unk1C0;
};
}








