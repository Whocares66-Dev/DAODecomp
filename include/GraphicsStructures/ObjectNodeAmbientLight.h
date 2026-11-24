#pragma once
#include "Graphics/IMemoryFootprint.h"
#include <Graphics/IAnimatableNode.h>

#include <Physics/ISimulatableNode.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <math.h>
namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    int pad10[(0x180-0x10)/4];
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
    virtual void GetWorldMatrix(void*);
    virtual int GetPhysicsActor();
    virtual void* GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void Update();
    virtual void SetFaceFXTransform(const float*, const float*, int);
    virtual FacialAnimation::IFaceAnimatableNode::Vector4Array* GetOrCreateVector4ArrayParameter(const ECBase::ECString& name);
    virtual void* SetVector4ArrayParameter(void* name, void* values);
    virtual void GetKind();
    virtual void* GetExportValue(int, unsigned char*);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void*);
    virtual void AttachPhysicsActors(void*);
    virtual void DetachPhysicsActors(void*);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void*);
    virtual void GetWorldTranslationXYZ(float*);
    virtual void CopyLocalTransformFrom(const void*);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void*);
    virtual void GetMemoryFootprint(int*, int*);
};
class ILight {
public:
    virtual ~ILight();
    virtual void MarkPriority();
    virtual void GetPosition(float*);
    virtual void vfC();
    virtual void vf10();
    virtual int Get();
};
class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void*, void*);
    virtual ~ObjectNodeLight();
    virtual void* GetExportValue(int, unsigned char*);
    virtual void Score(void*, float, int, int);
    virtual void SetRoom();
    virtual void RefreshBrightness();
    void Color(float*);
    float score;
    char pad188[0x18];
};
struct AmbientColor {
    float v[4];
    AmbientColor() { v[0] = 0.0; v[1] = 0.0; v[2] = 0.0; v[3] = 0.0; }
};
class ObjectNodeAmbientLight : public ObjectNodeLight {
public:
    ObjectNodeAmbientLight(void*, void*);
    virtual ~ObjectNodeAmbientLight();
    virtual void* GetExportValue(int, unsigned char*);
    virtual void Score(void*, float, int, int);
    virtual void GetMemoryFootprint(int*, int*);
    virtual void vf10();
    AmbientColor color;
};
}




