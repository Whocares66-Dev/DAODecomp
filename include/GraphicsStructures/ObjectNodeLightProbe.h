#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IMemoryFootprint.h"
#include <xmmintrin.h>
#include <Graphics/IAnimatableNode.h>
#include <Physics/ISimulatableNode.h>
#include <FacialAnimation/IFaceAnimatableNode.h>

namespace GraphicsStructures {
class ILight { public: virtual ~ILight(); virtual void MarkPriority(); virtual void GetPosition(float*); virtual void vfC(); virtual void vf10(); virtual int Get(); };
class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void*, void*); virtual ~ObjectNodeLight();
    virtual void* GetExportValue(int, unsigned char*); virtual void Score(float*, int, int, int); virtual void SetRoom(void*); virtual void RefreshBrightness();
    bool PassesRoomTest(int);
    float score; char pad188[0x18];
};
class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    ObjectNodeLightProbe(void*, void*); virtual ~ObjectNodeLightProbe();
    virtual void* GetExportValue(int, unsigned char*); virtual void Score(float*, int, int, int);
    virtual void GetMemoryFootprint(int*, int*); virtual void vf10();
    void* GetEnvMapHandle(); float* GetIrradianceRed(); float* GetIrradianceGreen(); float* GetIrradianceBlue();
};
}
