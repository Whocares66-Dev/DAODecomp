#pragma once
namespace Graphics { class GraphicsDriver; }
// GraphicsStructures::ObjectNodeAmbientLight, 0x1B0 bytes (structs.csv): its
// colour after ObjectNodeLight (0x1A0).
#include "GraphicsStructures/ObjectNodeLight.h"
#include <math.h>
namespace GraphicsStructures
{
struct AmbientColor
{
    float v[4];
    AmbientColor()
    {
        v[0] = 0.0;
        v[1] = 0.0;
        v[2] = 0.0;
        v[3] = 0.0;
    }
};
class ObjectNodeAmbientLight : public ObjectNodeLight
{
  public:
    ObjectNodeAmbientLight(Object *owner,
                           ObjectNodeBlueprint *blueprint); // 0x0053CF70
    virtual ~ObjectNodeAmbientLight();                      // 0x0053D010
    virtual void *GetExportValue(int tag,
                                 unsigned char *outOwnerValue); // 0x0053C930
    virtual void Score(const Math::Vector4f *center, float size, int room,
                       int otherRoom); // 0x0053D040
    virtual void GetMemoryFootprint(int *nodeBytes,
                                    int *otherBytes); // 0x0053C9E0
    virtual int vf10();
    AmbientColor color; // +0x1A0
};
typedef char ObjectNodeAmbientLight_size_check[sizeof(ObjectNodeAmbientLight) == 0x1B0 ? 1 : -1];

// The ambient light's blueprint, 0x150 bytes (structs.csv): its colour at
// +0x130.
class ObjectNodeAmbientLightBlueprint : public ObjectNodeBlueprint
{
  public:
    virtual bool IsAmbientLight() // folded return true 0x004137C0
    {
        return true;
    }
    virtual ObjectNodeBlueprint *GetAmbientLightBlueprint() // folded return this 0x0079AF30
    {
        return this;
    }
    ObjectNodeAmbientLightBlueprint();                      // 0x0055F410
    virtual ~ObjectNodeAmbientLightBlueprint();             // 0x0055F450
    virtual void GetMemoryFootprint(int *size, int *extra); // 0x005B3340
    virtual ObjectNode *Instantiate(char **cursor, void *context, Object *owner, Object *crustTarget,
                                    ObjectBlueprint *objectBlueprint,
                                    Graphics::GraphicsDriver *readerWord); // 0x0055F7E0
    virtual unsigned GetNodeSize();                   // 0x0055F440
    static void *__cdecl ConstructNode(void *memory, Object *owner,
                                       ObjectNodeBlueprint *blueprint); // 0x0055F280
    Math::Vector4f color;                                // +0x130
    bool useVariationTint;                               // +0x140, GFF field 0x18C4
    char pad141[0x0F];
};
typedef char ObjectNodeAmbientLightBlueprint_size_check[sizeof(ObjectNodeAmbientLightBlueprint) == 0x150 ? 1 : -1];
} // namespace GraphicsStructures
