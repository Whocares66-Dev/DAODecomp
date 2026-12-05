#pragma once
#include "Multithreading/SynchSafePointer.h"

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
    MeshBuilderGFF(void *owner);
    bool Load(const void *);
    bool ReadMeshChunk(Gff4::StructReader reader, MeshChunk *chunk);
    // 0x0057F3F0: a copy of the handle at +4 (one body with
    // PHYToBlueprintBuilder::GetBlueprint, which copies its own +4)
    Multithreading::SynchSafePointer<Mesh> GetMesh();
    Multithreading::SynchSafePointer<Mesh> mesh; // +4 the mesh being read (Load's fresh Mesh, owned through the
                                                 // list)
    void *graphicsDriver;
};
} // namespace GraphicsStructures
