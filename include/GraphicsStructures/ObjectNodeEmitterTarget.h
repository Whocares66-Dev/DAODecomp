#pragma once


#include <xmmintrin.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <Graphics/IAnimatableNode.h>
#include <Graphics/IMemoryFootprint.h>

#include <Physics/ISimulatableNode.h>

extern "C" void __cdecl _invalid_parameter_noinfo();

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    float m00, m01, m02, m03, m10, m11, m12, m13, m20, m21, m22, m23, m30, m31, m32, m33;
    static Matrix4x4f* Multiply(Matrix4x4f* out, const Matrix4x4f* a, const Matrix4x4f* b);
    void* InverseScaled(void* out, void* scale);
};
}

namespace Math {
struct __declspec(align(16)) Vector3f {
    float x, y, z;
};
}

namespace ECBase {
template<class T> class ECDynArray {
public:
    T* At(unsigned int index) {
        if (first != 0) {
            if (index < size()) {
                return &(*this)[index];
            }
        }
        return &s_default;
    }
    unsigned int size() const { return first == 0 ? 0 : (unsigned int)(last - first); }
    __forceinline T& operator[](unsigned int n) {
        if (!(n < size())) _invalid_parameter_noinfo();
        return *(first + n);
    }
    T* first;
    T* last;
    static T s_default;
};
}

namespace GraphicsStructures {
class ObjectNode;
}

namespace GraphicsStructures {
class Dependency {
public:
    virtual ~Dependency();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void Update();
};
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void* owner, void* blueprint);
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float*);
    virtual void GetWorldRotation(float*);
    virtual void UpdateAndGetWorldTranslation(float*);
    virtual void UpdateAndGetWorldRotation(float*);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float*, float*);
    virtual void* GetName();
    virtual void vf2C();
    virtual void vf30();
    virtual void GetKind();
    virtual void GetExportValue();
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform(void*, void*, void*);
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors();
    virtual void AttachPhysicsActors();
    virtual void DetachPhysicsActors();
    virtual void vf60();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint();
    virtual void vf74();
    virtual void CopyLocalTransformFrom();
    virtual void vf7C();
    virtual void SetOwner();
    virtual void MarkPhysicsMoved();
    virtual void GetWorldMatrix(void*);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
    virtual void GetMemoryFootprint(int*, int*);
    int pad0[1];
    ECBase::ECDynArray<ObjectNode*> children;   // +0x14
    int pad1[(0x20 - 0x1C) / 4];
    int unk20[4];              // +0x20
    int pad2[(0x60 - 0x30) / 4];
    Math::Matrix4x4f worldMatrix;      // +0x60
    Math::Matrix4x4f modelSpaceMatrix; // +0xA0
    int pad3[(0x154 - 0xE0) / 4];
    void* owner;               // +0x154
    int pad4[(0x180 - 0x158) / 4];
};
}

namespace GraphicsStructures {
class ObjectNodeEmitterTarget : public GraphicsStructures::ObjectNode {
public:
    virtual /*?*/ void GetKind(/* signature not read: see the disassembly */);  /* override slot 13, not yet matched */
    virtual void UpdateWorldTransform(void* a, void* b, void* c);  // override slot 17, matched, 0x00568F70
    virtual void ClearAttachDependency();  // override slot 26, matched, 0x00568F30
    virtual void DeleteAttachDependency();  // override slot 27, matched, 0x00568F40
    virtual void GetMemoryFootprint(int* a, int* b);  // override slot 1 of the table at +12, matched, 0x0057B9A0
    void SetFollowObject(Dependency* target);
    __forceinline void UpdateChildren(unsigned count, Math::Vector3f* sc, Math::Matrix4x4f* inv, Math::Matrix4x4f* prod) {
        for (unsigned i = 0; i < count; i++) {
            GraphicsStructures::ObjectNode* child = *children.At(i);
            void** slot = (*(void***)child) + 17;
            void* pv = worldMatrix.InverseScaled(inv, sc);
            Math::Matrix4x4f* m = Math::Matrix4x4f::Multiply(prod, &modelSpaceMatrix, (Math::Matrix4x4f*)pv);
            typedef void (__thiscall *Uwt)(void*, void*, void*, void*);
            ((Uwt)(*slot))(child, &worldMatrix, unk20, m);
        }
    }
    __forceinline ObjectNodeEmitterTarget(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {
        followDependency = 0;
    }
    static void* __cdecl CreateObjectNodeEmitterTarget(void* mem, void* owner, void* blueprint);
    virtual ~ObjectNodeEmitterTarget();
    Dependency* followDependency;  // +0x180 own, 4 files; also: void* followDependency (used, 1 files), GraphicsStructures::Dependency* followDependency (structs.csv, 1 files)
};
}
