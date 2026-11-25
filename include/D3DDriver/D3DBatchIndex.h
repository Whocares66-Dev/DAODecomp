#pragma once
// Drafted by tools/gen_headers.py for D3DDriver::D3DBatchIndex: verify and fix; every line is from what matched files prove.
// sizeof 0x7C (structs.csv / matched files), 0 virtual slots own, 10 overrides.
#include "D3DDriver/D3DBatch.h"
#include <stddef.h>
class StreamBinding; class VertexDeclaration;
namespace D3DDriver { class D3DStateCache; }
namespace Graphics { class IndexStream; class MemoryFootprintTally; }

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();  // override slot 0, 0x00871030
    virtual void vf18();  // override slot 6, 0x006C5100
    virtual int vf1C();  // override slot 7, 0x0042F940
    virtual void SetFont(void* font);  // override slot 8, 0x00840D30
    virtual int GetVertexCount();  // override slot 9, 0x00870880
    virtual void vf28();  // override slot 10, 0x0089AFA0
    virtual int GetResourceContext();  // override slot 11, 0x004FE900
    virtual void vf34();  // override slot 13, 0x0089AF90
    // slot 14 CollectResourceFootprint(Graphics::MemoryFootprintTally*), 0x00870F20: Graphics::Batch declares slot 14 only as an unnamed pure virtual, so it is not redeclared here
    virtual void Draw(D3DStateCache* cache, unsigned a2, unsigned a3, unsigned a4, unsigned a5);  // override slot 15, 0x00870DE0
    // virtual ~D3DBatchIndex();  // override slot 0 of the table at +4, 0x00871000 (not declared: secondary table)
    // virtual void GetMemoryFootprint(int*, int*);  // override slot 1 of the table at +4, 0x00870F00 (not declared: secondary table)
    D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);  // 0x00871170
    void DrawRange(D3DStateCache* a1, int a2, int a3, int a4, int a5, int a6, int a7, int a8, int a9, Graphics::IndexStream* a10);  // 0x00870E70
    void UnbindStreams(D3DStateCache* volatile cache, StreamBinding* binding, int unused);  // 0x00870C90

    unsigned firstVertex;  // +0x60 structs.csv
    unsigned primitiveCount;  // +0x64 structs.csv
    char pad_0068[0x4];  // +0x68 nothing proves a field here
    Graphics::IndexStream* indexStream;  // +0x6C structs.csv
    unsigned int minVertexIndex;  // +0x70 structs.csv
    unsigned int startIndex;  // +0x74 structs.csv
    unsigned int vertexCount;  // +0x78 structs.csv
};
}
typedef char D3DDriver__D3DBatchIndex_off_firstVertex[offsetof(D3DDriver::D3DBatchIndex, firstVertex) == 0x60 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_primitiveCount[offsetof(D3DDriver::D3DBatchIndex, primitiveCount) == 0x64 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_indexStream[offsetof(D3DDriver::D3DBatchIndex, indexStream) == 0x6C ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_minVertexIndex[offsetof(D3DDriver::D3DBatchIndex, minVertexIndex) == 0x70 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_startIndex[offsetof(D3DDriver::D3DBatchIndex, startIndex) == 0x74 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_off_vertexCount[offsetof(D3DDriver::D3DBatchIndex, vertexCount) == 0x78 ? 1 : -1];
typedef char D3DDriver__D3DBatchIndex_size[sizeof(D3DDriver::D3DBatchIndex) == 0x7C ? 1 : -1];
