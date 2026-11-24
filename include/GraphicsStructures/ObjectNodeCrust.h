#pragma once
#include <new>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <Graphics/IMemoryFootprint.h>
namespace GraphicsStructures {
class AttachDependency;
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void*, void*);
    void AddChild(ObjectNode*);
    virtual ~ObjectNode();
    virtual int* GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float*);
    virtual void GetWorldRotation(float*);
    virtual void UpdateAndGetWorldTranslation(float*);
    virtual void UpdateAndGetWorldRotation(float*);
    virtual void EnsureTransformsUpdated();
    virtual int* GetVertexStreamMask();
    virtual int* GetLocalTranslation();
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
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual FacialAnimation::IFaceAnimatableNode::Vector4Array* GetOrCreateVector4ArrayParameter(const ECBase::ECString& name);
    virtual void* SetVector4ArrayParameter(void* name, void* values);
    virtual void GetMemoryFootprint(int*, int*);
    char pad0[0x180 - 0x10];
};
class __declspec(align(16)) ObjectNodeCrust : public ObjectNode {
public:
    ObjectNodeCrust(void*, void*);
    virtual ~ObjectNodeCrust();
    virtual void* GetName();
    virtual void UpdateWorldTransform(void*, void*, void*);
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void GetKind() const;
    virtual void GetMemoryFootprint(int*, int*);
    static void* Create(void*, void*, void*);
    static void* CreateObjectNodeCrust(void*, void*, void*);
    int GetHookID();
    void SetAttachDependency(void*);
    int GetAttachDependency();
    int unk180;
    union { void* unk184; AttachDependency* attachDependency; };
};
}


