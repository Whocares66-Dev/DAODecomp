#pragma once
#include <d3d9.h>
#include "ECBase/ECDynArray.h"
#include "Graphics/Batch.h"
#include "D3DDriver/D3DVertexDeclaration.h"
namespace Graphics
{
class IndexRenderStream;
}

namespace D3DDriver
{
class D3DStateCache;
class D3DVertexStreamDriver;

unsigned int GetPrimitiveCount(unsigned int count, D3DPRIMITIVETYPE primitiveType); // 0x008680E0

// One vertex stream bound with its stream number, byte offset and stride
// (the single-stream form of BindVertexStreams 0x00870B50 reads these four
// words).
struct VertexStreamBinding
{
    D3DVertexStreamDriver *stream;
    unsigned int number;
    unsigned int offset;
    unsigned int stride;
};

// RTTI: derives from Graphics::Batch. Vftable 0x00B2E67C (IMemoryFootprint view
// at +4: 0x00B2E66C); slots 15-18 are its own; it also overrides Batch's slots
// 0, 2-5, 12 and 14. 0x6C bytes (CreateBatch 0x0086A710).
class D3DBatch : public Graphics::Batch
{
  public:
    // 0x00871050: Batch(typeTag, indexed), the four lists, then +0x64, +0x68,
    // +0x60 and +0x1C from the arguments
    D3DBatch(int typeTag, unsigned primitiveCount, D3DPRIMITIVETYPE primitiveType, unsigned firstVertex,
             D3DVertexDeclaration *declaration, bool indexed);
    virtual ~D3DBatch();                          // 0x00871010
    virtual void SetElementCount(unsigned count); // 0x00870850
    virtual void SetFirstVertex(unsigned v);      // 0x00870870
    virtual int GetParam();                       // 0x005097F0
    virtual int GetPrimitiveCount()               // slot 3: mov eax,[ecx+0x64], 0x0090AA60 (folded)
    {
        return primitiveCount;
    }
    virtual void AddVertexStream(Graphics::RenderStream *stream, int number, int offset, int stride,
                                 bool clear);                                     // 0x00871110
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // slot 14, 0x00870AE0
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // IMemoryFootprint slot 1, 0x00870A40
    virtual void Draw(D3DStateCache *cache, unsigned instances, unsigned offset, const VertexStreamBinding *single,
                      Graphics::IndexRenderStream *indexStreamOverride); // slot 15, 0x00870D40
    virtual D3DPRIMITIVETYPE GetPrimitiveType(); // slot 16, 0x0090AA50: mov eax,[ecx+0x68] (primitiveType);
                                                 // Draw/DrawRange pass it to DrawPrimitive
    virtual IDirect3DVertexBuffer9 *GetVertexStreamBuffer(unsigned index); // slot 17, 0x008709B0
    virtual unsigned GetVertexStreamStride(unsigned index);                // slot 18, 0x00870A00

    // Binds the given stream, or every stream of the batch; offset -1 means each
    // stream's own.
    void BindVertexStreams(D3DStateCache *cache, unsigned int instances, unsigned int offset,
                           const VertexStreamBinding *single,
                           Graphics::IndexRenderStream *unused); // 0x00870B50
    void DrawRange(D3DStateCache *cache, unsigned startVertex, unsigned primitiveCount, unsigned instances,
                   unsigned offset, const VertexStreamBinding *single,
                   Graphics::IndexRenderStream *unused); // 0x00870D90 (ret 0x1C): BindVertexStreams with
                                                         // the last four, DrawPrimitive with the first two

    D3DVertexDeclaration *vertexDeclaration;                   // +0x1C (constructor argument 5; ~D3DBatch 0x00870F40
                                                               // deletes it, Draw calls its slot 6 Bind)
    ECBase::ECDynArray<D3DVertexStreamDriver *> vertexStreams; // +0x20
    ECBase::ECDynArray<int> streamNumbers;                     // +0x30
    ECBase::ECDynArray<int> streamOffsets;                     // +0x40
    ECBase::ECDynArray<int> streamStrides;                     // +0x50
    unsigned firstVertex;           // +0x60 (structs.csv: DrawPrimitive StartVertex 0x00870D72)
    unsigned primitiveCount;        // +0x64 (structs.csv: DrawPrimitive PrimitiveCount
                                    // 0x00870D6F)
    D3DPRIMITIVETYPE primitiveType; // +0x68 (structs.csv: constructor 0x008710E8)
};
} // namespace D3DDriver
