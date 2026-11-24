#pragma once
// GraphicsStructures::ObjectNodeLightProbe, 0x1A0 bytes (structs.csv): no members of its own after ObjectNodeLight.
#include "GraphicsStructures/ObjectNodeLight.h"
#include <xmmintrin.h>
namespace GraphicsStructures {
class ObjectNodeLightProbe : public ObjectNodeLight {
public:
    ObjectNodeLightProbe(Object* owner, ObjectNodeBlueprint* blueprint);   // 0x0053CEC0
    virtual ~ObjectNodeLightProbe();                                         // 0x0053CF40
    virtual void* GetExportValue(int tag, unsigned char* outOwnerValue);     // 0x0053C920
    virtual void Score(const Math::Vector4f* center, float size, int room, int otherRoom);  // 0x0053D3E0
    virtual void GetMemoryFootprint(int* nodeBytes, int* otherBytes);        // 0x0053C9A0
    virtual void vf10();
    void* GetEnvMapHandle();                                                 // 0x0053C8E0
    float* GetIrradianceRed();                                               // 0x0053C8F0
    float* GetIrradianceGreen();                                             // 0x0053C900
    float* GetIrradianceBlue();                                              // 0x0053C910
};
typedef char ObjectNodeLightProbe_size_check[sizeof(ObjectNodeLightProbe) == 0x1A0 ? 1 : -1];
}
