#pragma once
namespace Graphics { class GraphicsDriver; }
// GraphicsStructures::ObjectNodePointLight, 0x1C0 bytes (structs.csv): its
// colour, radius, intensity, brightness and flicker after ObjectNodeLight
// (0x1A0).
#include "GraphicsStructures/ObjectNodeLight.h"
#include "GraphicsStructures/ExportValue.h"
#include <math.h>
#include <xmmintrin.h>
namespace Math
{
float FastSqrtNoRefine(float);
float ReciprocalNR(float);
} // namespace Math
namespace GraphicsStructures
{
// The point light's blueprint, 0x160 bytes (structs.csv); its fields as
// Instantiate 0x0055FAC0 copies them to the node.
class ObjectNodePointLightBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsPointLight() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeBlueprint *GetPointLightBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    ObjectNodePointLightBlueprint();          // 0x0055F380
    virtual ~ObjectNodePointLightBlueprint(); // 0x0055F400
    virtual void GetMemoryFootprint(int *outBytes,
                                    int *outSecondBytes); // 0x0055F1E0
    virtual ObjectNode *Instantiate(char **cursor, void *context, Object *owner, Object *crustTarget,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x0055FAC0
    virtual unsigned GetNodeSize();                   // 0x0055F3E0
    virtual unsigned char GetUseVariationTint();      // 0x0055F3F0
    static void *__cdecl ConstructNode(void *memory, Object *owner,
                                       ObjectNodeBlueprint *blueprint); // 0x0055F220
    Math::Vector4f color;                                // +0x130 (node SetColor)
    float radius;                                        // +0x140 (node radius)
    int unk144;                                          // +0x144
    float flicker[3];                                    // +0x148..+0x150 (the flicker controller's arguments; none
                                                         // when [0] <= 0)
    int mmhId;                                           // +0x154
    int affectDomain;                                    // +0x158
    bool isStatic;                                       // +0x15C
    volatile bool version;                               // +0x15D (Instantiate reads +0x15E before it)
    volatile bool canBeOccluded;                         // +0x15E
    bool useVariationTint;                               // +0x15F
};
typedef char ObjectNodePointLightBlueprint_size_check[sizeof(ObjectNodePointLightBlueprint) == 0x160 ? 1 : -1];
struct PointLightColor
{
    float v[4];
    PointLightColor()
    {
        v[0] = 0.0f;
        v[1] = 0.0f;
        v[2] = 0.0f;
        v[3] = 0.0f;
    }
};
class ObjectNodePointLight : public ObjectNodeLight
{
  public:
    ObjectNodePointLight(Object *owner,
                         ObjectNodeBlueprint *blueprint); // 0x0053CCA0
    virtual ~ObjectNodePointLight();                      // 0x0053CD60
    virtual void *GetExportValue(int tag,
                                 unsigned char *outOwnerValue); // 0x0053C890
    virtual void Score(const Math::Vector4f *center, float size, int room,
                       int otherRoom); // 0x0053D280
    virtual void RefreshBrightness();  // 0x0053CE60
    virtual void GetMemoryFootprint(int *nodeBytes,
                                    int *otherBytes); // 0x0053C960
    virtual int vf10();
    float Reach();                      // 0x0053C870
    void SetIntensity(float intensity); // 0x0053C880
    bool IsStatic() const;              // 0x0053C8D0
    void Color(float *out);             // 0x0053CD90 (ICF-folded with ObjectNodeAmbientLight::Color)
    void SetColor(const float *colour); // 0x0053CE10
    void SetRadius(float radius);       // 0x0053D0E0
    PointLightColor color;              // +0x1A0
    float radius;                       // +0x1B0
    float intensity;                    // +0x1B4
    float brightness;                   // +0x1B8
    float flickerMultiplier;            // +0x1BC
};
typedef char ObjectNodePointLight_size_check[sizeof(ObjectNodePointLight) == 0x1C0 ? 1 : -1];
} // namespace GraphicsStructures
