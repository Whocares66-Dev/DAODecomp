#pragma once
#include "Graphics/IMemoryFootprint.h"
#include "Graphics/RenderStream.h"
#include "Multithreading/SynchSafePointerList.h"
#include "Multithreading/SynchSafePointer.h"
#include "ECBase/ECString.h"
#include "ECBase/ECDynArray.h"

namespace Graphics
{
class GraphicsDriver;
class MemoryFootprintTally;
} // namespace Graphics

namespace GraphicsStructures
{
class MeshChunk;

// A loaded mesh: its chunks and the two device streams. RTTI: IMemoryFootprint
// at +0 (vftable 0x00AF8CA8), SynchSafePointerList<Mesh> at +4 (vftable
// 0x00AF8C9C, its virtual base at +0x74, 0xAC bytes in all: Mesh's
// GetMemoryFootprint adds 0xAC). Fields from structs.csv.
class Mesh : public Multithreading::SynchSafePointerList<Mesh>, public Graphics::IMemoryFootprint
{
  public:
    Mesh(Graphics::GraphicsDriver * flag);
    virtual MeshChunk *FindChunk(ECBase::ECString *name);
    virtual ECBase::ECString *GetName();                                          // 0x004F9390
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // 0x00555280
    virtual ~Mesh();
    virtual void GetMemoryFootprint(int *, int *);
    void SetDeviceBuffer0(Graphics::RenderStream *stream); // 0x005552B0 (folded: folded set dword 0x2c)
    ECBase::ECString name;                                 // +0x08
    int version;                                           // +0x24
    union {
        Graphics::GraphicsDriver * ownsDeviceBuffers;
        Graphics::GraphicsDriver *driver;
    }; // +0x28
    Graphics::RenderStream *deviceBuffer0; // +0x2C the vertex stream
    Graphics::RenderStream *deviceBuffer1; // +0x30 the index stream
    int indexFormat;
    ECBase::ECDynArray<MeshChunk *> chunks; // +0x38
    int vertexByteSize;
    int indexByteSize;
    int unk50[2];
    ECBase::ECDynArray<MeshChunk *> secondChunks; // +0x58 (searched by FindChunk after chunks)
    int unk68[3];
};
} // namespace GraphicsStructures
