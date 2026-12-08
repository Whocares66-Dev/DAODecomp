#pragma once
namespace Graphics
{
class MemoryFootprintTally;
}
// ObjectNodeWeapontrail is 0x1E0 bytes, with IRenderableNode at +0x180.
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Quaternion.h"
#include <stddef.h>
namespace Graphics
{
class VertexRenderStream;
}

namespace GraphicsStructures
{
class ObjectNodeWeapontrail : public GraphicsStructures::ObjectNode, public Graphics::IRenderableNode
{
  public:
    ObjectNodeWeapontrail(Object *owner,
                          ObjectNodeBlueprint *blueprint); // 0x005B1900
    virtual ~ObjectNodeWeapontrail();                      // 0x005B0E20
    virtual ECBase::ECString *GetName();                               // 0x005B0F00
    virtual int GetKind()
    {
        return 21;
    } // 0x005B0EF0
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *visitor);    // 0x005B0D50
    virtual void GetMemoryFootprint(int *size, int *shared); // 0x005B0CD0
    virtual Math::Matrix4x4f *GetWorldMatrix();                         // 0x0055B430
    virtual Math::Matrix4x4f *GetModelWorldMatrix();                    // 0x005B0EE0
    virtual void Render(Renderer::RenderContext *context);                      // 0x005B1840
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance();                     // 0x0055B440
    virtual Graphics::IBaseObject *GetOwnerObject();         // 0x00541610
    virtual void UpdateBonePalette();                        // 0x005B1820
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index);              // 0x005B0C70
    virtual bool RemoveTextureParameter(ECBase::ECString *name);     // 0x005B0CB0
    virtual Graphics::IRenderable *GetOwnerRenderable(); // 0x0053D9A0
    void UpdateTrail();                                  // 0x005B0F60

    float length;                                // +0x1AC
    void *segments;                              // +0x1B0
    Graphics::VertexRenderStream *positionStream;  // +0x1B4
    Graphics::VertexRenderStream *attributeStream; // +0x1B8
    int segmentCount;                            // +0x1BC
    bool enabled;                                // +0x1C0
    bool resetPending;                           // +0x1C1
    bool fading;                                 // +0x1C2
    bool curved;                                 // +0x1C3
    Quaternion previousRotation;                 // +0x1C4 structs.csv
    float fadeProgress;                          // +0x1D4
    char pad_01D8[0x8];                          // +0x1D8 to the end, nothing proves a field
};
} // namespace GraphicsStructures
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_length
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, length) == 0x1AC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_segments
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, segments) == 0x1B0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_positionStream
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, positionStream) == 0x1B4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_attributeStream
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, attributeStream) == 0x1B8 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_segmentCount
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, segmentCount) == 0x1BC ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_enabled
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, enabled) == 0x1C0 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_resetPending
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, resetPending) == 0x1C1 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_fading
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, fading) == 0x1C2 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_curved
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, curved) == 0x1C3 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_previousRotation
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, previousRotation) == 0x1C4 ? 1 : -1];
typedef char GraphicsStructures__ObjectNodeWeapontrail_off_fadeProgress
    [offsetof(GraphicsStructures::ObjectNodeWeapontrail, fadeProgress) == 0x1D4 ? 1 : -1];
typedef char
    GraphicsStructures__ObjectNodeWeapontrail_size[sizeof(GraphicsStructures::ObjectNodeWeapontrail) == 0x1E0 ? 1 : -1];
