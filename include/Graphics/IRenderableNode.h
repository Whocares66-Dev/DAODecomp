#pragma once
// Graphics::IRenderableNode: the renderable-node interface the node classes carry as a base (+0x180 in ObjectNodeMesh,
// ObjectNodeEmitter and ObjectNodeEmitterGroup, ObjectNodeCloth, ObjectNodeTerrain...), 0x2C bytes.
// Table: its own vftable 0x00AF7554 has 35 slots. Offsets 0x08-0x1C are pure virtual. The other slots hold folded
// stubs, GetUserParamName, and the destructor at 0x88. Some method annotations name shared implementations used in
// derived tables, such as ObjectNodeMesh's at +0x180 (0x00AF8E7C). Unnamed slots use slotNN.
// Data: +4 a dword the constructor clears (Stub::ClearDword_0x0), +0xC the stamp (-1), +0x10 an ECDynArray<unsigned>,
// +0x20 the Umbra block (three Umbra references), +0x24 the flags (0x20000), +0x28 -1.
#include "ECBase/ECDynArray.h"
#include "Stub.h"

namespace Math { class Sphere; }
namespace Renderer { class LightState; }
namespace ECBase { class ECString; }

template<> ECBase::ECDynArray<unsigned int>::ECDynArray(unsigned int count);  // 0x0040D610
template<> __declspec(nothrow) void std::vector<unsigned int>::_Tidy();

namespace Graphics {
class IBaseObject;
class IRenderable;

class IRenderableNode {
public:
    virtual int GetPrimitiveCount();                                    // 0x00559FA0 (slot 0x00, base: ReturnZero)
    virtual int GetVertexCount();                                       // 0x00563790 (slot 0x04)
    virtual float* GetWorldMatrix();                                    // 0x0055B430 (slot 0x08)
    virtual float* GetModelWorldMatrix();                               // 0x005B0EE0 (slot 0x0C)
    virtual void* GetName() = 0;                                        // 0x10
    virtual void Render(void* context) = 0;                                       // 0x14
    virtual void* GetMaterialInstance();                                // 0x0055B440 (slot 0x18)
    virtual int GetKind() = 0;                                          // 0x1C
    virtual bool slot08();                                              // 0x20, base: ReturnFalse
    virtual bool SetTintColor(void* color);                             // 0x24
    virtual void slot0A(void*);                                         // 0x28, NoOp_4
    virtual bool slot0B(void*);                                         // 0x2C, ReturnFalse_4
    virtual void SetUserParameters(void*);                              // 0x30, NoOp_4
    virtual void GetUserParamName(void* out);                           // 0x00533060 (slot 0x34)
    virtual IBaseObject* GetOwnerObject();                              // 0x38
    virtual bool slot0F();                                              // 0x3C, ReturnFalse
    virtual void UpdateBonePalette();                                   // 0x40
    virtual void RenderPasses(void*, void*, void*);                     // 0x44, NoOp_12
    virtual void slot12(void*);                                         // 0x48
    virtual bool SetVector4ArrayParameter(int name, void* array);       // 0x00559F20 (slot 0x4C)
    virtual unsigned char SetVectorParameter(void* name, void* value);  // 0x00559EF0 (slot 0x50)
    virtual unsigned char SetFloatParameter(void* name, float value);   // 0x00559F50 (slot 0x54)
    virtual bool SetTextureParameter(void* name, void* texture);        // 0x005B2260 (slot 0x58)
    virtual bool RemoveTextureParameter(unsigned int name);             // 0x005B0CB0 (slot 0x5C)
    virtual bool GetTextureDefaultName(void* name, void* out);          // 0x60
    virtual void SetFlagBit4(unsigned char on);                         // 0x64
    virtual Renderer::LightState* GetLightState();                                   // 0x68
    virtual int GetRoomId();                                            // 0x00564950 (slot 0x6C)
    virtual void* GetBoundingSphere();                                  // 0x70
    virtual void GetWorldTranslationXYZ(float* out);                    // 0x74
    virtual bool slot1E();                                              // 0x78
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere* sphere); // 0x7C
    virtual void* slot20();                                             // 0x80
    virtual IRenderable* GetOwnerRenderable();                          // 0x0053D9A0 (slot 0x84)
    virtual ~IRenderableNode();                                         // 0x0053AE30 (slot 0x88)

    __forceinline IRenderableNode() throw()
        : stamp(-1), items(0), umbraBlock(0), flags(0x20000), unk28(-1) {}
    void SyncUmbraProperties(unsigned int oldFlags);                    // 0x0053AD40
    bool SetTextureParameter(const ECBase::ECString& name, const ECBase::ECString& resourceName);  // 0x00559F80

    struct Head {  // +4: the umbra partition mark's first word, cleared by Stub::ClearDword_0x0
        unsigned unk4;
        __forceinline Head() throw() { reinterpret_cast<Stub*>(this)->ClearDword_0x0(); }
    } data;  // +4
    unsigned unk8;
    int stamp;  // +0xC (-1)
    ECBase::ECDynArray<unsigned int> items;                             // +0x10
    void* umbraBlock;                                                   // +0x20
    unsigned int flags;                                                 // +0x24
    int unk28;
};
}
