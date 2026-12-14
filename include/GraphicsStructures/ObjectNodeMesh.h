#pragma once
#include "ECBase/ECDynArray.h"
#include "GraphicsStructures/ObjectNode.h"
#include "Graphics/IRenderableNode.h"
#include "GraphicsStructures/IObjectNodeMesh.h"
#include "Multithreading/SynchSafePointer.h"

namespace Graphics
{
class MemoryFootprintTally;
class VertexRenderStream;
} // namespace Graphics
// GraphicsStructures::ObjectNodeMesh, from the exe: ObjectNode (+0), the
// renderable-node interface at +0x180 and the mesh interface IObjectNodeMesh at
// +0x1AC (the constructor 0x0055B8E5 stores its vftable 0x00AF8E04 there; the
// scalar deleting destructor's adjustors are {384}, {4}, {8}, {12}). Members:
// DAOAddressLibrary data/structs.csv.
namespace Renderer
{
class LightStateOwner;
}
namespace Math
{
class AABB;
}
namespace Math
{
class Matrix4x4f;
}
namespace GraphicsStructures
{
class ObjectNodeBlueprint;
}
namespace Math
{
class VectorUA4f;
struct Float4;
} // namespace Math
namespace ECBase
{
class ECString;
}

namespace GraphicsStructures
{
class Mesh;
class Morph;
class VertexElement;

class ObjectNodeMesh : public ObjectNode, public Graphics::IRenderableNode, public IObjectNodeMesh
{
  public:
    ObjectNodeMesh(Object *owner, GraphicsStructures::ObjectNodeBlueprint *blueprint);             // 0x0055B860
    virtual ~ObjectNodeMesh();                                                                     // 0x0055B280
    virtual void UpdateWorldTransform(Math::Matrix4x4f *, Math::Matrix4x4f *, Math::Matrix4x4f *); // 0x0055A450
    virtual bool ApplyMorph(GraphicsStructures::Morph *, bool highLod, int);
    virtual void BakeWorldPlacement();                                       // 0x0055AD80
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *); // 0x0055A900
    virtual void GetMemoryFootprint(int *, int *);                           // 0x00559EB0
    virtual void *LockVertexBuffer(VertexElement **, unsigned int *);
    virtual void *LockIndexBuffer(unsigned int *, unsigned int *);
    virtual void UnlockVertexBuffer();                                                            // 0x0055A3B0
    virtual void UnlockIndexBuffer();                                                             // 0x0055A400
    virtual bool SetVertexPositions(ECBase::ECDynArray<float> *positions);                        // 0x0055ABD0
    virtual bool SetColor(Math::VectorUA4f *);                                                    // 0x00559E10
    virtual void ReplaceMesh(ECBase::ECString *name);                                             // 0x0055BC10
    virtual bool RebuildRenderMesh(unsigned count, void *vertexData, VertexElement *declaration); // 0x0055B680
    virtual Graphics::IRenderableNode *vf2C() // folded get this plus 0x180 or null 0x0055B420
    {
        return this;
    }
    virtual ECBase::ECString *GetName();             // both bases' slot (thunk 0x005B2480 in the +0x180 table)
    virtual int GetPrimitiveCount();                 // 0x00559FA0
    virtual int GetVertexCount();                    // 0x00563790
    virtual Math::Matrix4x4f *GetWorldMatrix();      // 0x0055B430
    virtual Math::Matrix4x4f *GetModelWorldMatrix(); // 0x005B0EE0
    virtual Graphics::MaterialObjectInstance *GetMaterialInstance(); // 0x0055B440
    virtual unsigned char slot08();                                  // 0x0055B450 (castRuntimeShadow)
    virtual bool IsMultiPass();                                      // 0x004137C0
    virtual bool SetVector4ArrayParameter(ECBase::ECString *name,
                                          ECBase::ECDynArray<Math::VectorUA4f> *array);        // 0x00559F20
    virtual unsigned char SetVectorParameter(ECBase::ECString *name, Math::VectorUA4f *value); // 0x00559EF0
    virtual unsigned char SetFloatParameter(ECBase::ECString *name, float value);              // 0x00559F50
    virtual bool SetTextureParameter(ECBase::ECString *name, ECBase::ECString *texture);       // 0x00559F80
    virtual bool RemoveTextureParameter(ECBase::ECString *name);                               // 0x005B0CB0
    virtual bool GetTextureDefaultName(ECBase::ECString *name, ECBase::ECString *out);         // 0x0055AFA0
    virtual Renderer::LightStateOwner *GetLightState();                                        // 0x004F6A90
    virtual int GetRoomId();                                                                   // 0x00564950
    // Renderable slots 29 and 30 dispatch through ObjectNode at 0x005B2430 and
    // 0x005B2450.
    virtual void GetWorldPosition(float *out);
    virtual bool slot1E();
    virtual Graphics::IRenderable *GetOwnerRenderable();   // 0x0053D9A0
    virtual Graphics::IBaseObject *GetOwnerObject();       // 0x00541610
    virtual void Render(Renderer::RenderContext *context); // 0x00559D80
    virtual int GetKind();                                 // both bases' slot (the +0x180 thunk 0x0055B480)
    virtual bool SetTintColor(Math::VectorUA4f *);         // 0x0055A970
    virtual void UpdateBonePalette();                      // 0x0055B180
    virtual void RenderPasses(Renderer::RenderContext *context, Graphics::MaterialPass *pass,
                              unsigned int index);                  // 0x00559DD0
    virtual void SetFlagBit4(unsigned char);                        // 0x0055AA50
    virtual Math::Sphere *GetBoundingSphere();                      // 0x00559EA0
    virtual unsigned char GetWorldBoundingSphere(Math::Sphere *);   // 0x0055A6D0
    virtual unsigned char GetMeshChunkFlag_0x1D0();                 // slot 33, 0x0055A370
    virtual void GetBounds(Math::Sphere *sphere, Math::AABB *aabb); // slot 34, 0x0055A390
    virtual unsigned char GetByte1C9();                             // slot 35, 0x0055B460
    virtual unsigned char GetByte1CA();                             // slot 36, 0x0055B470
    static GraphicsStructures::ObjectNodeMesh *Construct(
        void *where, Object *owner,
        GraphicsStructures::ObjectNodeBlueprint *blueprint); // 0x0057CB20
    VertexElement *MergeVertexDeclarations(VertexElement *declA,
                                           VertexElement *declB); // 0x0055A7C0
    void CreateMaterialInstance(const ECBase::ECString &name);    // 0x0055A050
    void ApplyTextureVariant();                                   // 0x0055AB10 (no arguments, plain ret;
                                                                  // Object::SetTextureVariant 0x005459E0 calls it
                                                                  // per mesh node)

    void OverrideTextures(const wchar_t *textures);                      // 0x00559D60 (forwards to the material
                                                                         // instance at +0x150)
    void SetLightmapOffsetAndScale(const Math::VectorUA4f *offsetScale); // 0x00559D70 (forwards to the
                                                                         // material instance at +0x150)
    ECBase::ECString *GetMeshName();                                     // 0x0055A360 (+0x130 of the object at
                                                                         // +0x174; callers compare it as an ECString)

    // UpdateBonePalette (0x0055B180) copies three 16-byte rows from each bone's skin matrix.
    Math::Float4 *bonePalette;                    // +0x1B0, three skin matrix rows per bone
    unsigned short bonePaletteRowCount;           // +0x1B4
    unsigned short bonePaletteStamp;              // +0x1B6 (frame stamp in UpdateBonePalette
                                                  // 0x0055B180; zeroed in ctor 0x0055B860)
    Graphics::VertexRenderStream *ptr1B8;         // +0x1B8 (RebuildRenderMesh 0x0055B680 creates it;
                                                  // CollectResourceFootprint 0x0055A900 calls its slot 5)
    Renderer::LightStateOwner *lightState1BC;     // +0x1BC (released through
                                                  // GraphicsStructuresManager::ReleaseLightState)
    Multithreading::SynchSafePointer<Mesh> sp1C0; // +0x1C0 (released by the destructor: 0x00538F30)
    unsigned char castRuntimeShadow;              // +0x1C8 (ctor 0x0055B860 stores blueprint slot 41)
    unsigned char cutAway;                        // +0x1C9 (SetEnvModelCutAwayOverride 0x00546650,
                                                  // GetByte1C9 0x0055B460)
    unsigned char punchThrough;                   // +0x1CA (ctor 0x0055B860 stores blueprint slot 43;
                                                  // GetByte1CA 0x0055B470)
};
} // namespace GraphicsStructures
