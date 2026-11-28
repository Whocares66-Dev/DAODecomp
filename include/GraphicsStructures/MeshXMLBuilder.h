#pragma once
// Drafted by tools/gen_headers.py for GraphicsStructures::MeshXMLBuilder:
// verify and fix; every line is from what matched files prove.
#include "ECBase/ECString.h"
#include "Gff4/FlatRef.h"
#include "GraphicsStructures/XMLBuilder.h"
#include "Multithreading/SynchSafePointer.h"
#include <vector>
#include <stddef.h>
namespace Gff4
{
class FlatRef;
}
namespace Graphics
{
class Model;
}

namespace GraphicsStructures
{
class MeshChunkXMLBuilder;

class MeshXMLBuilder : public GraphicsStructures::XMLBuilder
{
  public:
    virtual void AddChunk(MeshChunkXMLBuilder *chunkBuilder);              // new slot 3, 0x00580240
    virtual Multithreading::SynchSafePointer<Graphics::Model> TakeModel(); // new slot 4, 0x00581180
    // Slot 0 uses the scalar deleting destructor at 0x00580040.
    virtual ~MeshXMLBuilder();                               // 0x0057FF30
    virtual void ReadAttributes(const wchar_t **attributes); // override slot 1, 0x0057F780
    virtual void Finish();                                   // override slot 2, 0x00581640
    MeshXMLBuilder(const Multithreading::SynchSafePointer<Graphics::Model> &modelPointer,
                   Gff4::FlatRef flatRef); // 0x005810F0
    void SetName(const wchar_t *n);        // 0x0057F610
    void SetVersion(int value);            // 0x0057F620 (folded)
    void WriteIndexFormat();               // 0x005815E0
    void WriteVertexAndIndexData(int a1, int a2, int a3, int a4,
                                 bool flag); // 0x00580B30

    ECBase::ECString name;                                   // +0x8
    int version;                                             // +0x24
    Multithreading::SynchSafePointer<Graphics::Model> model; // +0x28
    std::vector<MeshChunkXMLBuilder *> chunks;               // +0x30
    Gff4::FlatRef flatRef40;                                 // +0x40
    char pad_tail[0x60];                                     // +0x4C to the end, nothing proves a field
};
} // namespace GraphicsStructures
typedef char
    GraphicsStructures__MeshXMLBuilder_off_name[offsetof(GraphicsStructures::MeshXMLBuilder, name) == 0x8 ? 1 : -1];
typedef char
    GraphicsStructures__MeshXMLBuilder_off_version[offsetof(GraphicsStructures::MeshXMLBuilder, version) == 0x24 ? 1
                                                                                                                 : -1];
typedef char
    GraphicsStructures__MeshXMLBuilder_off_model[offsetof(GraphicsStructures::MeshXMLBuilder, model) == 0x28 ? 1 : -1];
typedef char GraphicsStructures__MeshXMLBuilder_off_chunks[offsetof(GraphicsStructures::MeshXMLBuilder, chunks) == 0x30
                                                               ? 1
                                                               : -1];
typedef char GraphicsStructures__MeshXMLBuilder_off_flatRef40
    [offsetof(GraphicsStructures::MeshXMLBuilder, flatRef40) == 0x40 ? 1 : -1];
typedef char GraphicsStructures__MeshXMLBuilder_size[sizeof(GraphicsStructures::MeshXMLBuilder) == 0xAC ? 1 : -1];
