#pragma once
#include "Multithreading/SynchSafePointer.h"
namespace Graphics
{
class GraphicsDriver;
}
namespace ECBase
{
class ECString;
}
class Resources;

namespace Gff4
{
class StructReader;
}

namespace GraphicsStructures
{
class Mesh;
class MeshChunk;
class MeshBuilderGFF
{
  public:
    virtual ~MeshBuilderGFF();
    MeshBuilderGFF(Graphics::GraphicsDriver *owner);
    bool Load(const ECBase::ECString *);
    bool ReadMesh(Gff4::StructReader reader, Resources *resource);
    bool ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk);
    // 0x0057F3F0: a copy of the handle at +4 (one body with
    // PHYToBlueprintBuilder::GetBlueprint, which copies its own +4)
    Multithreading::SynchSafePointer<Mesh> GetMesh();
    Multithreading::SynchSafePointer<Mesh> mesh; // +4 the mesh being read (Load's fresh Mesh, owned through the
                                                 // list)
    Graphics::GraphicsDriver *graphicsDriver;
};
} // namespace GraphicsStructures
