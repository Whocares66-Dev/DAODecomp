#pragma once
#include <xmmintrin.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
namespace Graphics { class IMemoryFootprint { public: virtual ~IMemoryFootprint(); virtual void GetMemoryFootprint(unsigned int*, unsigned int*) = 0; }; }
namespace GraphicsStructures {
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    ObjectNode(void*, void*);
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix(); virtual void GetWorldTranslation(float*); virtual void GetWorldRotation(float*);
    virtual void UpdateAndGetWorldTranslation(float*); virtual void UpdateAndGetWorldRotation(float*);
    virtual void EnsureTransformsUpdated(); virtual void GetVertexStreamMask(); virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float*, float*); virtual void* GetName(); virtual void vf2C(); virtual void vf30();
    virtual void GetWorldMatrix(void*); virtual void GetPhysicsActor(); virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor(); virtual void MarkPhysicsMoved(); virtual void Update();
    virtual void SetFaceFXTransform(const float*, const float*, int); virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void*, const wchar_t*, void*);
    virtual void GetKind(); virtual int GetExportValue(); virtual void SetRoom(); virtual void vf40();
    virtual void UpdateWorldTransform(); virtual void UpdateBindPose(); virtual void ApplyMorph();
    virtual void BakeWorldPlacement(); virtual void CreatePhysicsActors(void*); virtual void AttachPhysicsActors(void*);
    virtual void DetachPhysicsActors(void*); virtual void IsWorldPlacementBaked(); virtual void AttachToObject();
    virtual void ClearAttachDependency(); virtual void DeleteAttachDependency(); virtual void CollectResourceFootprint(void*);
    virtual void GetWorldTranslationXYZ(float*); virtual void CopyLocalTransformFrom(const void*);
    virtual void GetSimulatableNode(); virtual void SetOwner(void*);
    void GetMemoryFootprint(int*, int*);
    char pad10[0x164];
    union { char* envMapBase; char* unk174; };
    char pad178[8];
};
class ILight { public: virtual ~ILight(); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void vfC(); virtual void vf10(); virtual int Get(); };
class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void*, void*); virtual ~ObjectNodeLight();
    virtual int GetExportValue(); virtual void Score(float*, int, int, int); virtual void SetRoom(); virtual void RefreshBrightness();
    bool PassesRoomTest(int);
    float score; char pad188[0x18];
};
class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    ObjectNodeLightProbe(void*, void*); virtual ~ObjectNodeLightProbe();
    virtual int GetExportValue(); virtual void Score(float*, int, int, int);
    virtual void GetMemoryFootprint(unsigned int*, unsigned int*); virtual void vf10();
    void* GetEnvMapHandle(); float* GetIrradianceRed(); float* GetIrradianceGreen(); float* GetIrradianceBlue();
};
}
