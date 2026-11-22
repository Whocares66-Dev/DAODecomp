#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"

#include <math.h>
#include <xmmintrin.h>
namespace Math { struct __declspec(align(16)) Vector4f { float x,y,z,w; }; float FastSqrtNoRefine(float); float ReciprocalNR(float); }
namespace { struct PositionRef { const Math::Vector4f& point; __forceinline PositionRef(const Math::Vector4f& v):point(v) {} __forceinline PositionRef(const PositionRef& v):point(v.point) {} }; }
namespace GraphicsStructures {
class ExportValue { public: char pad0[0x10]; float* value; };
class Object { public: ExportValue* FindExportValueByTarget(float*); };
class ObjectNodePointLightBlueprint { public: char pad[0x15c]; bool isStatic; };
struct ColorVec { float g,r,b,w; };
struct Color4 { float v[4]; Color4() { v[0]=0.0f; v[1]=0.0f; v[2]=0.0f; v[3]=0.0f; } };
class ObjectNode : public Graphics::IAnimatableNode, public Physics::ISimulatableNode, public FacialAnimation::IFaceAnimatableNode, public Graphics::IMemoryFootprint {
public:
    virtual ~ObjectNode();
    virtual void GetModelSpaceMatrix();
    virtual void GetWorldTranslation(float *pos4);
    virtual void GetWorldRotation(float *quat4);
    virtual void UpdateAndGetWorldTranslation(float *pos4);
    virtual void UpdateAndGetWorldRotation(float *quat4);
    virtual void EnsureTransformsUpdated();
    virtual void GetVertexStreamMask();
    virtual void GetLocalTranslation();
    virtual void GetBindMatrices(float *bind16, float *inverseBind16);
    virtual void *GetName();
    virtual void GetWorldMatrix(void *outMatrix);
    virtual void GetPhysicsActor();
    virtual void GetOwnerSimulatable();
    virtual void ClearPhysicsActor();
    virtual void MarkPhysicsMoved();
    virtual void SetFaceFXTransform(const float *rotation4, const float *translation4, int unused);
    virtual void GetOrCreateVector4ArrayParameter();
    virtual int SetVector4ArrayParameter(void *thisAt8, const wchar_t *name, void *values);
    virtual void GetMemoryFootprint(int *a, int *b);
    virtual void GetKind();
    virtual void *GetExportValue(int id, unsigned char *found);
    virtual void SetRoom();
    virtual void vf40();
    virtual void UpdateWorldTransform();
    virtual void UpdateBindPose();
    virtual void ApplyMorph();
    virtual void BakeWorldPlacement();
    virtual void CreatePhysicsActors(void *physicsScene);
    virtual void AttachPhysicsActors(void *physicsScene);
    virtual void DetachPhysicsActors(void *arg);
    virtual void IsWorldPlacementBaked();
    virtual void AttachToObject();
    virtual void ClearAttachDependency();
    virtual void DeleteAttachDependency();
    virtual void CollectResourceFootprint(void *visitor);
    virtual void GetWorldTranslationXYZ(float *xyz);
    virtual void CopyLocalTransformFrom(const void *other);
    virtual void GetSimulatableNode();
    virtual void SetOwner(void *owner);
    char pad0[0x154 - 0x10];
    Object* object154;
    char pad158[0x174 - 0x158];
    ObjectNodePointLightBlueprint* blueprint;
    char pad178[0x180 - 0x178];
};
class ILight { public: virtual ~ILight(); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void* GetName(); virtual void vf10(); virtual void Get(); };
class ObjectNodeLight : public ObjectNode, public ILight {
public:
 ObjectNodeLight(void*,void*); virtual ~ObjectNodeLight();
 virtual void Score(PositionRef, float, int, int); virtual void RefreshBrightness();
 virtual void GetKind(); virtual void* GetExportValue(int, unsigned char*); virtual void SetRoom();
 virtual void GetMemoryFootprint(int*,int*); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void* GetName(); virtual void vf10(); virtual void Get();
 void Color(ColorVec*); bool PassesRoomTest(int);
 float score; void* room; int affectDomain; int mmhId; bool priority; bool canBeOccluded; char useVariationTint; unsigned char version;
};
class ObjectNodePointLight : public ObjectNodeLight {
public:
 ObjectNodePointLight(void*,void*); virtual ~ObjectNodePointLight();
 virtual void* GetExportValue(int, unsigned char*); virtual void Score(PositionRef,float,int,int); virtual void RefreshBrightness();
 virtual void GetMemoryFootprint(int*,int*); virtual void vf10();
 float Reach(); void SetIntensity(float); bool IsStatic() const; void SetColor(const float*); void SetRadius(float);
 char pad198[8]; Color4 color; float radius; float intensity; float brightness; float flickerMultiplier;
};
}

