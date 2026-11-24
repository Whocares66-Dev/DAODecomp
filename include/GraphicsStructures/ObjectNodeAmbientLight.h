#pragma once
// GraphicsStructures::ObjectNodeAmbientLight, 0x1B0 bytes (structs.csv): its colour after ObjectNodeLight (0x1A0).
#include "GraphicsStructures/ObjectNodeLight.h"
#include <math.h>
namespace GraphicsStructures {
struct AmbientColor {
    float v[4];
    AmbientColor() { v[0] = 0.0; v[1] = 0.0; v[2] = 0.0; v[3] = 0.0; }
};
class ObjectNodeAmbientLight : public ObjectNodeLight {
public:
    ObjectNodeAmbientLight(Object* owner, ObjectNodeBlueprint* blueprint);  // 0x0053CF70
    virtual ~ObjectNodeAmbientLight();                                        // 0x0053D010
    virtual void* GetExportValue(int tag, unsigned char* outOwnerValue);      // 0x0053C930
    virtual void Score(const Math::Vector4f* center, float size, int room, int otherRoom);  // 0x0053D040
    virtual void GetMemoryFootprint(int* nodeBytes, int* otherBytes);         // 0x0053C9E0
    virtual void vf10();
    AmbientColor color;  // +0x1A0
};
typedef char ObjectNodeAmbientLight_size_check[sizeof(ObjectNodeAmbientLight) == 0x1B0 ? 1 : -1];
}
