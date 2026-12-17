#pragma once
// Graphics::IRenderableNode: the renderable-node interface the node classes
// carry as a base (+0x180 in ObjectNodeMesh, ObjectNodeEmitter and
// ObjectNodeEmitterGroup, ObjectNodeCloth, ObjectNodeTerrain...), 0x2C bytes.
// Table: its own vftable 0x00AF7554 has 35 slots. Offsets 0x08-0x1C are pure
// virtual. The other slots hold folded stubs, GetUserParamName, and the
// destructor at 0x88. Some method annotations name shared implementations used
// in derived tables, such as ObjectNodeMesh's at +0x180 (0x00AF8E7C). Unnamed
// slots use slotNN. Data: +4 a dword the constructor clears
// (folded clear dword 0x0), +0xC the stamp (-1), +0x10 an ECDynArray<unsigned>,
// +0x20 the Umbra block (three Umbra references), +0x24 the flags (0x20000),
// +0x28 -1.
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/UserParamMap.h"

namespace Math
{
class Sphere;
class VectorUA4f;
class Matrix4x4f;
} // namespace Math
namespace Renderer
{
struct UmbraBinding;
class LightStateOwner;
class RenderContext;
} // namespace Renderer
namespace ECBase
{
class ECString;
}

namespace Graphics
{
class IBaseObject;
class IRenderable;
class MaterialObjectInstance;
class MaterialPass;

class IRenderableNode
{
  public:
    virtual int GetPrimitiveCount();                                     // 0x00559FA0 (slot 0x00, base: ReturnZero)
    virtual int GetVertexCount();                                        // 0x00563790 (slot 0x04)
    virtual Math::Matrix4x4f *GetWorldMatrix() = 0;                      // 0x0055B430 (slot 0x08)
    virtual Math::Matrix4x4f *GetModelWorldMatrix() = 0;                 // 0x005B0EE0 (slot 0x0C)
    virtual ECBase::ECString *GetName() = 0;                             // 0x10
    virtual void Render(Renderer::RenderContext *context) = 0;           // 0x14
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance() = 0; // 0x0055B440 (slot 0x18)
    virtual int GetKind() = 0;                                           // 0x1C
    virtual unsigned char GetCastRuntimeShadow();                        // 0x20, base: ReturnFalse
    virtual bool SetTintColor(Math::VectorUA4f *color);                  // 0x24
    virtual void SetClearColor(const Math::VectorUA4f *)
    {
    } // slot 0x28, NoOp_4 in the base
    virtual bool slot0B(void *);                          // 0x2C, ReturnFalse_4
    virtual void SetUserParameters(UserParamMap *);       // 0x30, NoOp_4
    virtual void GetUserParamName(ECBase::ECString *out); // 0x00533060 (slot 0x34)
    virtual IBaseObject *GetOwnerObject();                // 0x38
    virtual bool IsMultiPass();                           // 0x3C, ReturnFalse
    virtual void UpdateBonePalette();                     // 0x40
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                              unsigned int index);                                // 0x44, NoOp_12
    virtual bool SetMatrixParameter(ECBase::ECString *name, const float *matrix); // 0x48
    virtual bool SetVector4ArrayParameter(ECBase::ECString *name,
                                          ECBase::ECDynArray<Math::VectorUA4f> *array);        // 0x00559F20 (slot 0x4C)
    virtual unsigned char SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value); // 0x00559EF0 (slot 0x50)
    virtual unsigned char SetFloatParameter(ECBase::ECString *name, float value);              // 0x00559F50 (slot 0x54)
    virtual bool SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture);       // 0x005B2260 (slot 0x58)
    virtual bool RemoveTextureParameter(ECBase::ECString *name);                               // 0x005B0CB0 (slot 0x5C)
    virtual bool GetTextureDefaultName(ECBase::ECString *name, ECBase::ECString *out);         // 0x60
    virtual void SetFlagBit4(unsigned char on);                                                // 0x64
    virtual Renderer::LightStateOwner *GetLightState();                                        // 0x68
    virtual int GetRoomId();                                                                   // 0x00564950 (slot 0x6C)
    virtual Math::Sphere *GetBoundingSphere();                                                 // 0x70
    virtual void GetWorldPosition(float *out);                                                 // 0x74
    virtual bool slot1E();                                                                     // 0x78
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere *sphere);                        // 0x7C
    virtual void *slot20();                                                                    // 0x80
    virtual IRenderable *GetOwnerRenderable();                                                 // 0x0053D9A0 (slot 0x84)
    virtual ~IRenderableNode();                                                                // 0x0053AE30 (slot 0x88)

    IRenderableNode() : stamp(-1), items(0), umbraBlock(0), flags(0x20000), lightSubsetId(-1)
    {
    }
    void SyncUmbraProperties(unsigned int oldFlags); // 0x0053AD40
    // Sets (on) or clears render flag bits and resyncs the Umbra object when the flags changed. Always inlined;
    // through a derived pointer it stores via the adjusted base (ObjectNodeEmitterGroupBlueprint::AttachToObject
    // 0x005B3400: lea ecx, [esi + 0x180] then mov [ecx + 0x24]).
    void SetRenderFlag(unsigned int bits, bool on)
    {
        unsigned int old = flags;
        unsigned int value = on ? old | bits : old & ~bits;
        flags = value;
        if (value != old)
            SyncUmbraProperties(old);
    }
    bool SetTextureParameter(const ECBase::ECString &name,
                             const ECBase::ECString &resourceName); // 0x00559F80

    struct Head
    { // +4: the umbra partition mark's first word, cleared by
      // folded clear dword 0x0 (0x00451780)
        unsigned partitionMask;
        unsigned frameStamp; // +8; the constructor leaves it (ShadowMaps::GetFrameStamp writes both words)
        Head();
    } data;                                             // +4
    void GetClasses(unsigned int *count, void ***data); // 0x0046C790
    int stamp;                                          // +0xC (-1)
    ECBase::ECDynArray<void *> items;                   // +0x10 the submission groups that accepted the node (Classify)
    Renderer::UmbraBinding *umbraBlock;                 // +0x20
    unsigned int flags;                                 // +0x24
    int lightSubsetId;                                  // +0x28 (-1)
};
} // namespace Graphics
