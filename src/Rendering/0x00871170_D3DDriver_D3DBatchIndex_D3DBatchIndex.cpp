#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
namespace Graphics { class MemoryFootprintTally; }

// Batch's recovered header embeds smaller, independent base declarations.
#define _purecall(...) CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
#define Token BatchToken
#define IMemoryFootprint BatchMemoryFootprint
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token
#undef _purecall

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    D3DBatch(int a, int b, int c, int d, int e, int f);
    virtual ~D3DBatch();
    virtual void SetElementCount(unsigned count);
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
    virtual ~D3DBatchIndex();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad1C[(0x70 - 0x1C) / 4];
    int unk70;
    int unk74;
    int unk78;
};
}

// FUNCTION: 0x00871170
D3DDriver::D3DBatchIndex::D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8)
    : D3DBatch(p1, p2, p3, p4, p8, 1)
{
    unk70 = p7;
    unk74 = p6;
    unk78 = p5;
}
