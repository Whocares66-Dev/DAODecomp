#pragma once
#include <new>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0; }; }
namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
 ObjectNode(void*, void*);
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
 virtual void GetKind();
 virtual void* GetExportValue(int, unsigned char*);
 virtual void SetRoom(void*);
 virtual void vf40();
 virtual void UpdateWorldTransform();
 virtual void UpdateBindPose(void*);
 virtual bool ApplyMorph(void*, int, int);
 virtual void BakeWorldPlacement();
 virtual void CreatePhysicsActors(void*);
 virtual void AttachPhysicsActors(void*);
 virtual void DetachPhysicsActors(void*);
 virtual bool IsWorldPlacementBaked();
 virtual void AttachToObject();
 virtual void ClearAttachDependency();
 virtual void DeleteAttachDependency();
 virtual void CollectResourceFootprint(void*);
 virtual void GetWorldTranslationXYZ(float*);
 virtual void CopyLocalTransformFrom(const void*);
 virtual void* GetSimulatableNode();
 virtual void SetOwner(void*);
 virtual void GetWorldMatrix(void*);
 virtual void GetPhysicsActor();
 virtual void GetOwnerSimulatable();
 virtual void ClearPhysicsActor();
 virtual void MarkPhysicsMoved();
 virtual void SetFaceFXTransform(const float*, const float*, int);
 virtual void GetOrCreateVector4ArrayParameter();
 virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
 virtual void GetMemoryFootprint(unsigned int*, unsigned int*);
 char pad10[0x16c];
};
class ObjectNodeUsePoint : public ObjectNode {
public:
 ObjectNodeUsePoint(void* owner, void* blueprint) : ObjectNode(owner, blueprint) {}
 virtual void GetKind();
 virtual void GetMemoryFootprint(unsigned int* size, unsigned int* shared);
 static void* Create(void* where, void* owner, void* blueprint);
};
}


