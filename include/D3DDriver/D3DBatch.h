#pragma once
#include <d3d9.h>
#include "ECBase/ECDynArray.h"
#include "Graphics/Batch.h"
#include "D3DDriver/D3DVertexStreamDriver.h"

namespace D3DDriver {
class D3DStateCache;
class D3DVertexStreamDriver;

// One vertex stream bound with its stream number, byte offset and stride
// (the single-stream form of BindVertexStreams 0x00870B50 reads these four words).
struct VertexStreamBinding {
    D3DVertexStreamDriver* stream;
    unsigned int number;
    unsigned int offset;
    unsigned int stride;
};

// RTTI: derives from Graphics::Batch. Vftable slots 15-18 are its own; it also
// overrides Batch's slots 0, 2-5, 12 and 14 (CollectResourceFootprint 0x00870AE0;
// Batch.h still declares slot 14 as an unnamed pure virtual, so it is not declared here).
class D3DBatch : public Graphics::Batch {
public:
    virtual ~D3DBatch();                                                                  // 0x00871010
    virtual void SetElementCount(unsigned count);                                         // 0x00870850
    virtual void SetFirstVertex(unsigned v);                                              // 0x00870870
    virtual int GetParam();                                                               // 0x005097F0
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);  // 0x00871110
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5);              // slot 15, 0x00870D40
    virtual void vf40();                                                                  // slot 16
    virtual IDirect3DVertexBuffer9* GetVertexStreamBuffer(unsigned index);                // slot 17, 0x008709B0
    virtual unsigned GetVertexStreamStride(unsigned index);                               // slot 18, 0x00870A00

    // Binds the given stream, or every stream of the batch; offset -1 means each stream's own.
    void BindVertexStreams(D3DStateCache* cache, unsigned int instances, unsigned int offset,
                           unsigned int single, unsigned int unused);                     // 0x00870B50

    void* unk1C;                                          // +0x1C
    ECBase::ECDynArray<D3DVertexStreamDriver*> vertexStreams;  // +0x20
    ECBase::ECDynArray<int> streamNumbers;                // +0x30
    ECBase::ECDynArray<int> streamOffsets;                // +0x40
    ECBase::ECDynArray<int> streamStrides;                // +0x50
    // constructor 0x00871050 stores +0x60, +0x64, +0x68 from its arguments; SetFirstVertex 0x00870870 writes +0x60,
    // SetElementCount 0x00870850 reads +0x68 and stores the 0x008680E0 result at +0x64; allocations 0x0086A7D5, 0x0086AA15 push 0x6c
    unsigned firstVertex;                                 // +0x60
    unsigned primitiveCount;                              // +0x64
    unsigned primitiveType;                               // +0x68
};
}

typedef char D3DBatch_size[sizeof(D3DDriver::D3DBatch) == 0x6c ? 1 : -1];
