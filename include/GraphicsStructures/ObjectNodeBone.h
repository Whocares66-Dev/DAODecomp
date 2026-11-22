#pragma once
#include <xmmintrin.h>
namespace Graphics { class IAnimatableNode { public: virtual ~IAnimatableNode(); }; class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*); }; }
namespace Physics { class ISimulatableNode { public: virtual ~ISimulatableNode(); virtual void GetWorldMatrix(void*); virtual void GetPhysicsActor(); virtual void GetOwnerSimulatable(); virtual void ClearPhysicsActor(); virtual void MarkPhysicsMoved(); virtual void Update(); }; }
namespace FacialAnimation { class IFaceAnimatableNode { public: virtual ~IFaceAnimatableNode(); virtual void SetFaceFXTransform(const float*, const float*, int); virtual void GetOrCreateVector4ArrayParameter(); virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*); }; }
namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    union { float m[16]; struct { float m00,m01,m02,m03,m10,m11,m12,m13,m20,m21,m22,m23,m30,m31,m32,m33; }; };
    static void FromQuaternionTranslation(Matrix4x4f*, const void*, const void*);
    static Matrix4x4f* Multiply(Matrix4x4f*, const Matrix4x4f*, const Matrix4x4f*);
    Matrix4x4f* InverseRigid(Matrix4x4f*);
};
class Vector4f { public: float v[4]; };
}
namespace Core { class VectorBase { public: int unk0[4]; void GetVectorRange(void**, void**); }; }
namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void*, void*);
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix(); virtual void GetWorldTranslation(); virtual void GetWorldRotation(); virtual void UpdateAndGetWorldTranslation();
    virtual void UpdateAndGetWorldRotation(); virtual void EnsureTransformsUpdated(); virtual void vf1C(); virtual void GetLocalTranslation();
    virtual void GetBindMatrices(); virtual void GetName(); virtual void vf2C(); virtual void vf30();
    virtual void GetKind(); virtual void GetExportValue(); virtual void SetRoom(); virtual void vf40();
    virtual void UpdateWorldTransform(int, int, int);
    virtual void UpdateBindPose(void*);
    virtual void ApplyMorph(); virtual void BakeWorldPlacement(); virtual void CreatePhysicsActors(); virtual void AttachPhysicsActors(); virtual void DetachPhysicsActors(); virtual void IsWorldPlacementBaked(); virtual void AttachToObject(); virtual void vf68(); virtual void vf6C(); virtual void CollectResourceFootprint(); virtual void vf74(); virtual void CopyLocalTransformFrom(); virtual void GetSimulatableNode(); virtual void SetOwner();
    virtual void GetWorldMatrix(void*); virtual void GetPhysicsActor(); virtual void GetOwnerSimulatable(); virtual void ClearPhysicsActor(); virtual void MarkPhysicsMoved(); virtual void Update();
    virtual void SetFaceFXTransform(const float*, const float*, int); virtual void GetOrCreateVector4ArrayParameter(); virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    Core::VectorBase children;
    char pad20[0x80];
    Math::Matrix4x4f modelSpaceMatrix;
    Math::Vector4f localRotation;
    char padF0[0x10];
    Math::Vector4f restTranslation;
    char pad110[0x70];
};
class ObjectNodeBone : public ObjectNode {
public:
    virtual void GetKind();
    virtual void UpdateWorldTransform(int, int, int);
    virtual void UpdateBindPose(void*);

    virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
    __forceinline ObjectNodeBone(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
    // The checked entry point takes the destination on the stack and permits null.
    static void* ConstructAt(void* where, void* owner, void* blueprint);
    union { Math::Matrix4x4f bindInverse; Math::Matrix4x4f unk180; };
    Math::Matrix4x4f unk1C0;
};
}








