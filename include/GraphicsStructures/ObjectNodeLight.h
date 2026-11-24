#pragma once
// GraphicsStructures::ObjectNodeLight and its light interface ILight (vftable at +0x180), from the exe: ObjectNode's
// primary slots, then the new pure slot 33 (Score) and slot 34 (RefreshBrightness); ILight's five pure slots after its
// destructor. The point, ambient and probe lights derive from it (their own headers).
#include "GraphicsStructures/ObjectNode.h"

class CRoom;
namespace Math { struct Vector4f; }

namespace GraphicsStructures {
class ILight {
public:
    virtual ~ILight() {}                                   // 0x0053CAD0
    virtual void MarkPriority() = 0;
    virtual void GetPosition(float* out) = 0;
    virtual void* GetLightName() = 0;
    virtual void vf10() = 0;
    virtual int Get() = 0;
};

class ObjectNodeLight : public ObjectNode, public ILight {
public:
    ObjectNodeLight(Object* owner, ObjectNodeBlueprint* blueprint);                         // 0x0053CAF0
    virtual ~ObjectNodeLight();                                                             // 0x0053CC50
    virtual int GetKind();
    virtual void* GetExportValue(int id, unsigned char* type);                              // 0x0053C860
    virtual void SetRoom(void* room);                                                       // 0x0053D150
    virtual void Score(const Math::Vector4f& center, float size, int room, int otherRoom) = 0;  // slot 33
    virtual void RefreshBrightness();                                                       // slot 34
    virtual void MarkPriority();                                                            // 0x0053CC30
    virtual void GetPosition(float* out);
    virtual void* GetLightName();
    virtual void vf10();
    virtual int Get();                                                                      // 0x0053CC40
    void Color(float* out);                                                                 // 0x0053CD90
    bool PassesRoomTest(int roomId);                                                        // 0x0053D210

    float score;              // +0x184
    CRoom* room;              // +0x188
    int affectDomain;         // +0x18C
    int mmhId;                // +0x190
    bool priority;            // +0x194
    bool canBeOccluded;       // +0x195
    char useVariationTint;    // +0x196
    unsigned char version;    // +0x197
    int pad198[2];            // +0x198
    float colorR, colorG, colorB, colorA;  // +0x1A0
};
}
