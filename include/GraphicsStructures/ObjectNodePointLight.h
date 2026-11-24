#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ExportValue.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"

namespace Math { struct Vector4f; }
#include <math.h>
#include <xmmintrin.h>
namespace Math { float FastSqrtNoRefine(float); float ReciprocalNR(float); }
namespace { struct PositionRef { const Math::Vector4f& point; __forceinline PositionRef(const Math::Vector4f& v):point(v) {} __forceinline PositionRef(const PositionRef& v):point(v.point) {} }; }
namespace GraphicsStructures {
class Object;

class ObjectNodePointLightBlueprint { public: char pad[0x15c]; bool isStatic; };
struct ColorVec { float g,r,b,w; };
struct Color4 { float v[4]; Color4() { v[0]=0.0f; v[1]=0.0f; v[2]=0.0f; v[3]=0.0f; } };
class ILight { public: virtual ~ILight(); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void* GetName(); virtual void vf10(); virtual void Get(); };
class ObjectNodeLight : public ObjectNode, public ILight {
public:
 ObjectNodeLight(void*,void*); virtual ~ObjectNodeLight();
 virtual void Score(PositionRef, float, int, int); virtual void RefreshBrightness();
 virtual int GetKind(); virtual void* GetExportValue(int, unsigned char*); virtual void SetRoom(void*);
 virtual void GetMemoryFootprint(int*,int*); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void* GetName(); virtual void vf10(); virtual void Get();
 void Color(float*); bool PassesRoomTest(int);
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

