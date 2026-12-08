#pragma once
namespace Graphics
{
class MemoryFootprintTally;
}
namespace Graphics
{
class IRenderableNode;
}
// GraphicsStructures::ObjectNodeEmitterGroup: a node holding several emitters
// (0x250 bytes). ObjectNode (+0) and the renderable-node interface at +0x180
// (vftables 0x00AF7E14, 0x00AF7DF4/DE0/DD4, 0x00AF7D44). Constructor
// 0x0053D7F0, destructor 0x0053D9B0 (deleting 0x0053DA90). Several of its
// overrides share code with ObjectNodeEmitter's (folded).
#include "GraphicsStructures/ObjectNode.h"
#include "GraphicsStructures/ObjectNodeEmitter.h"
#include "Graphics/IRenderableNode.h"
#include "Math/Sphere.h"
#include "Math/Vector4f.h"
#include "Quaternion.h"

namespace GraphicsStructures
{
class ObjectNodeEmitterGroupBlueprint;

class ObjectNodeEmitterGroup : public ObjectNode, public Graphics::IRenderableNode
{
  public:
    ObjectNodeEmitterGroup(Object *owner,
                           ObjectNodeBlueprint *blueprint); // 0x0053D7F0
    virtual ~ObjectNodeEmitterGroup();                      // 0x0053D9B0
    virtual ECBase::ECString *GetName();                                // 0x005B0F00
    virtual Graphics::IRenderableNode *vf2C();              // folded get this plus 0x180 or null
    virtual int GetKind()
    {
        return 22;
    }                                                        // folded return twenty two
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *);           // folded no-op (ret 4)
    virtual bool vf84(void *);                               // 33, folded return false 4
    virtual bool vf88(void *);                               // 34, folded return false 4
    virtual void GetMemoryFootprint(int *bytes, int *extra); // 0x0053D4E0
    virtual Math::Matrix4x4f *GetWorldMatrix();                         // 0x0055B430
    virtual Math::Matrix4x4f *GetModelWorldMatrix();                    // 0x005B0EE0
    virtual void Render(Renderer::RenderContext *context);                      // 0x0053D520
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance();                     // 0x0055B440
    virtual Graphics::IBaseObject *GetOwnerObject();         // 0x00541610
    virtual void UpdateBonePalette();                        // 0x0053D5A0
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass, unsigned int index); // 0x0053D660
    virtual Graphics::IRenderable *GetOwnerRenderable();     // 0x0053D9A0

    void AddEmitter(ObjectNodeEmitter *emitter); // 0x0053DA60
    void SetEmitterCutoffOpacity(float opacity); // 0x0053D790

    ObjectNodeEmitterGroupBlueprint *groupBlueprint; // +0x1AC
    char pad1B0[0x10];
    Math::Sphere bounds;                              // +0x1C0
    Math::Vector4f head;                              // +0x1F0
    Math::Vector4f unk200;                            // +0x200
    Quaternion unk210;                                // +0x210
    Math::Vector4f unk220;                            // +0x220
    Math::Vector4f unk230;                            // +0x230
    ECBase::ECDynArray<ObjectNodeEmitter *> emitters; // +0x240
};
} // namespace GraphicsStructures
