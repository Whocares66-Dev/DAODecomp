#pragma once
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/IAnimatableNode.h"
#include "Physics/ISimulatableNode.h"
#include "FacialAnimation/IFaceAnimatableNode.h"
#include <xutility>

struct NodeOwner { int pad0[0x2d4 / 4]; float tint0, tint1, tint2, tint3; };
class CRoom { public: int pad0[5]; int roomId; };
namespace GraphicsStructures {
class ILight {
public:
    virtual ~ILight() {}
    virtual void MarkPriority() = 0;
    virtual void vf08() = 0; virtual void vf0C() = 0; virtual void vf10() = 0; virtual int Get() = 0;
};
class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(void* owner, void* blueprint);
    virtual ~ObjectNodeLight();
    virtual int GetKind();
    virtual void* GetExportValue(int a0, unsigned char* a1);
    virtual void SetRoom(void* r);
    virtual void _purecall() = 0;
    virtual void RefreshBrightness();
    virtual void MarkPriority();
    virtual void vf08(); virtual void vf0C();
    virtual void vf10();
    virtual int Get();
    float score;
    CRoom* room;
    int affectDomain;
    int mmhId;
    bool priority;
    bool canBeOccluded;
    char useVariationTint;
    unsigned char version;
    int pad3[(0x1a0 - 0x198) / 4];
    float colorR, colorG, colorB, colorA;
    void Color(float* out);
    bool PassesRoomTest(int roomId);
};
}
