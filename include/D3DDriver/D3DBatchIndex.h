#pragma once
// Drafted by tools/gen_headers.py for D3DDriver::D3DBatchIndex: verify and fix;
// every line is from what matched files prove. sizeof 0x7C (structs.csv /
// matched files), 0 virtual slots own, 10 overrides.
#include "D3DDriver/D3DBatch.h"
#include "D3DDriver/D3DIndexStreamDriver.h"
#include <stddef.h>
class StreamBinding;
class VertexDeclaration;
namespace D3DDriver
{
class D3DStateCache;
}
namespace Graphics
{
class MemoryFootprintTally;
}

namespace D3DDriver
{
class D3DBatchIndex : public D3DDriver::D3DBatch
{
  public:
    virtual ~D3DBatchIndex();                                                     // override slot 0, 0x00871030
    virtual void SetStartIndex(unsigned int index);                               // override slot 6, 0x006C5100
    virtual int GetStartIndex();                                                  // override slot 7, 0x0042F940
    virtual void SetVertexCount(unsigned int count);                              // override slot 8, 0x00840D30
    virtual int GetVertexCount();                                                 // override slot 9, 0x00870880
    virtual void SetMinVertexIndex(unsigned int index) { minVertexIndex = index; }                           // override slot 10, 0x0089AFA0
    virtual int GetResourceContext();                                             // override slot 11, 0x004FE900
    virtual void SetIndexStream(void *stream) { indexStream = (Graphics::IndexRenderStream *)stream; }                                    // override slot 13, 0x0089AF90
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally *tally); // override slot 14, 0x00870F20
    virtual void Draw(D3DStateCache *cache, unsigned a2, unsigned a3, unsigned a4,
                      unsigned a5); // override slot 15, 0x00870DE0 (a5: an index
                                    // stream overriding +0x6C, or 0)
    virtual void GetMemoryFootprint(int *bytes,
                                    int *other); // IMemoryFootprint slot 1 (table at +4), 0x00870F00
    // 0x00871170: D3DBatch(typeTag, primitiveCount, primitiveType, firstVertex,
    // declaration, true), then +0x70/+0x74/+0x78
    D3DBatchIndex(int typeTag, unsigned primitiveCount, unsigned primitiveType, unsigned firstVertex,
                  unsigned vertexCount, unsigned startIndex, unsigned minVertexIndex,
                  D3DVertexDeclaration *declaration);
    void DrawRange(D3DStateCache *cache, int baseVertexIndex, int minVertexIndex, int numVertices, int startIndex,
                   int primCount, int instances, int offset, int single,
                   Graphics::IndexRenderStream *indexStreamOverride); // 0x00870E70
    void UnbindStreams(D3DStateCache *volatile cache, StreamBinding *binding,
                       int unused); // 0x00870C90

    Graphics::IndexRenderStream *indexStream; // +0x6C structs.csv (its slot 5 CollectResourceFootprint,
                                              // slot 8 the index buffer)
    unsigned int minVertexIndex;              // +0x70 structs.csv
    unsigned int startIndex;                  // +0x74 structs.csv
    unsigned int vertexCount;                 // +0x78 structs.csv
};
} // namespace D3DDriver
typedef char D3DDriver__D3DBatchIndex_off_indexStream[offsetof(D3DDriver::D3DBatchIndex, indexStream) == 0x6C ? 1 : -1];
typedef char
    D3DDriver__D3DBatchIndex_off_minVertexIndex[offsetof(D3DDriver::D3DBatchIndex, minVertexIndex) == 0x70 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_startIndex[offsetof(D3DDriver::D3DBatchIndex, startIndex) == 0x74 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_vertexCount[offsetof(D3DDriver::D3DBatchIndex, vertexCount) == 0x78 ? 1 : -1];
typedef char D3DDriver__D3DBatch_size[sizeof(D3DDriver::D3DBatch) == 0x6C ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_size[sizeof(D3DDriver::D3DBatchIndex) == 0x7C ? 1 : -1];
