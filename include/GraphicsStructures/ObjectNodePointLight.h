#pragma once
// GraphicsStructures::ObjectNodePointLight, 0x1C0 bytes (structs.csv): its colour, radius, intensity, brightness and
// flicker after ObjectNodeLight (0x1A0).
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ExportValue.h"
#include <math.h>
#include <xmmintrin.h>
namespace Math { float FastSqrtNoRefine(float); float ReciprocalNR(float); }
namespace GraphicsStructures {
class ObjectNodePointLightBlueprint { public: char pad[0x15c]; bool isStatic; };
struct PointLightColor { float v[4]; PointLightColor() { v[0]=0.0f; v[1]=0.0f; v[2]=0.0f; v[3]=0.0f; } };
class ObjectNodePointLight : public ObjectNodeLight {
public:
    ObjectNodePointLight(Object* owner, ObjectNodeBlueprint* blueprint);  // 0x0053CCA0
    virtual ~ObjectNodePointLight();                                        // 0x0053CD60
    virtual void* GetExportValue(int tag, unsigned char* outOwnerValue);    // 0x0053C890
    virtual void Score(const Math::Vector4f* center, float size, int room, int otherRoom);  // 0x0053D280
    virtual void RefreshBrightness();                                       // 0x0053CE60
    virtual void GetMemoryFootprint(int* nodeBytes, int* otherBytes);       // 0x0053C960
    virtual void vf10();
    float Reach();                                                          // 0x0053C870
    void SetIntensity(float intensity);                                     // 0x0053C880
    bool IsStatic() const;                                                  // 0x0053C8D0
    void SetColor(const float* colour);                                     // 0x0053CE10
    void SetRadius(float radius);                                           // 0x0053D0E0
    PointLightColor color;    // +0x1A0
    float radius;             // +0x1B0
    float intensity;          // +0x1B4
    float brightness;         // +0x1B8
    float flickerMultiplier;  // +0x1BC
};
typedef char ObjectNodePointLight_size_check[sizeof(ObjectNodePointLight) == 0x1C0 ? 1 : -1];
}
