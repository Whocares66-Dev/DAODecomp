#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IMemoryFootprint.h"
#include <Graphics/IAnimatableNode.h>

#include <Physics/ISimulatableNode.h>
#include <FacialAnimation/IFaceAnimatableNode.h>
#include <math.h>
namespace GraphicsStructures {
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
    virtual void SetRoom(void*);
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




