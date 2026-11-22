#pragma once
#include <new>
#include <Graphics/IMemoryFootprint.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>

namespace GraphicsStructures {
class __declspec(align(16)) ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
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
    virtual void GetWorldMatrix(void*);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
    virtual void GetMemoryFootprint(int*, int*);
    virtual void GetKind();
    virtual void GetExportValue();
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors();
    virtual void AttachPhysicsActors();
    virtual void DetachPhysicsActors();
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint();
    virtual void GetWorldTranslationXYZ();
    virtual void CopyLocalTransformFrom();
    virtual void GetSimulatableNode();
    virtual void SetOwner();
    char pad10[0x170];
};
class ObjectNodeSnaptoPoint : public ObjectNode {
public:
    ObjectNodeSnaptoPoint(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
    virtual void GetMemoryFootprint(int* size, int* shared);
    static void* Create(void* where, void* owner, void* blueprint);
};
}
