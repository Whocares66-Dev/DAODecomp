#pragma once
namespace Graphics { class GraphicsDriver; }
namespace Graphics
{
class MemoryFootprintTally;
}
// GraphicsStructures::ObjectNodeMeshBlueprint: an ObjectNodeBlueprint (0x130)
// for mesh / VFX mesh nodes. Size 0x1D0 (16-aligned; constructor 0x0057D7D0,
// destructor 0x0057CDB0, Instantiate 0x0057D010). Vftable 0x00AFA65C.
#include "GraphicsStructures/ObjectNodeBlueprint.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"
#include "Multithreading/SynchSafePointer.h"
#include "Math/Vector4f.h"
#include <stddef.h>
#include <vector>

namespace Graphics
{
class RenderStream;
class Texture;
}

namespace GraphicsStructures
{
class MeshChunk;

class ObjectNodeMesh;
class ObjectNodeMeshBlueprint : public ObjectNodeBlueprint
{
  public:
    void ApplyMorphVertices(ObjectNodeMesh *node, Graphics::RenderStream *indexBuffer,
                            Graphics::RenderStream *vertexBuffer); // 0x0057D430
    ObjectNodeMeshBlueprint();                                     // 0x0057D7D0
    virtual ~ObjectNodeMeshBlueprint();                            // 0x0057CDB0
    virtual void GetMemoryFootprint(int *a, int *b);               // 0x0057CD50
    virtual ObjectNode *Instantiate(char **cursor, void *aux, Object *owner, Object *crustTarget,
                                    ObjectBlueprint *blueprint,
                                    Graphics::GraphicsDriver *driver);    // 0x0057D010
    virtual unsigned GetNodeSize();                  // 0x0057CEB0
    virtual void AttachToObject(Object *a1, GraphicsStructures::ObjectNode *a2); // 0x0057CC30
    virtual void ApplyMorph(void *morphHandle, const void *weights,
                            char apply);                                 // 0x0057D940
    virtual void CollectMaterialNames(std::vector<ECBase::ECString> *names); // 0x0057CF30
    virtual unsigned char GetUseVariationTint();                         // 0x0057CF00
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *collector);              // 0x0057CC70
    virtual bool IsMesh() // slot 12: the exe's folded return true (0x004137C0)
    {
        return true;
    }
    virtual ObjectNodeMeshBlueprint *vf68() // slot 26: the exe's folded return this (0x0079AF30)
    {
        return this;
    }
    virtual ObjectNodeMeshBlueprint *GetMeshBlueprint() // slot 27: the exe's folded return this (0x0079AF30)
    {
        return this;
    }

    virtual unsigned char GetByte_0x1A4(); // 0x0057CED0, vftable +0xA4
    virtual unsigned char GetByte_0x1A8(); // 0x0057CEE0, vftable +0xA8
    virtual unsigned char GetByte_0x1A9(); // 0x0057CEF0, vftable +0xAC

    ECBase::ECString meshName;                           // +0x130
    MeshChunk *boundingShape;                            // +0x14C
    unsigned int vertexCount;                            // +0x150
    unsigned int meshIndex;                              // +0x154
    ECBase::ECString materialName;                       // +0x158
    Multithreading::SynchSafePointer<Graphics::Texture> diffuseMap;   // +0x174
    Multithreading::SynchSafePointer<Graphics::Texture> normalMap;    // +0x17C
    Multithreading::SynchSafePointer<Graphics::Texture> specularMask; // +0x184
    Multithreading::SynchSafePointer<Graphics::Texture> tintMask;     // +0x18C
    Multithreading::SynchSafePointer<Graphics::Texture> heraldryMap;  // +0x194
    Graphics::RenderStream *indexBuffer;                 // +0x19C
    Graphics::RenderStream *vertexBuffer;                // +0x1A0
    unsigned char castRuntimeShadow;                     // +0x1A4
    unsigned char castBakedShadow;                       // +0x1A5
    unsigned char receiveRuntimeShadow;                  // +0x1A6
    unsigned char receiveBakedShadow;                    // +0x1A7
    unsigned char cutAway;                               // +0x1A8
    unsigned char punchThrough;                          // +0x1A9
    unsigned char useVariationTint;                      // +0x1AA
    unsigned char defaultHidden;                         // +0x1AB
    unsigned char isVFXMesh;                             // +0x1AC
    unsigned char unk1AD;                                // +0x1AD
    unsigned char unk1AE;                                // +0x1AE
    unsigned char unk1AF;                                // +0x1AF
    Math::Vector4f vfxColor;                             // +0x1B0
    ECBase::ECDynArray<unsigned int> boneIndices;        // +0x1C0
};
} // namespace GraphicsStructures

typedef char
    ObjectNodeMeshBlueprint_o130[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, meshName) == 0x130 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o14C[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, boundingShape) == 0x14C
                                              ? 1
                                              : -1];
typedef char
    ObjectNodeMeshBlueprint_o158[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, materialName) == 0x158 ? 1 : -1];
typedef char
    ObjectNodeMeshBlueprint_o174[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, diffuseMap) == 0x174 ? 1 : -1];
typedef char
    ObjectNodeMeshBlueprint_o19C[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, indexBuffer) == 0x19C ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_o1A4
    [offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, castRuntimeShadow) == 0x1A4 ? 1 : -1];
typedef char
    ObjectNodeMeshBlueprint_o1B0[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, vfxColor) == 0x1B0 ? 1 : -1];
typedef char
    ObjectNodeMeshBlueprint_o1C0[offsetof(GraphicsStructures::ObjectNodeMeshBlueprint, boneIndices) == 0x1C0 ? 1 : -1];
typedef char ObjectNodeMeshBlueprint_size[sizeof(GraphicsStructures::ObjectNodeMeshBlueprint) == 0x1D0 ? 1 : -1];
