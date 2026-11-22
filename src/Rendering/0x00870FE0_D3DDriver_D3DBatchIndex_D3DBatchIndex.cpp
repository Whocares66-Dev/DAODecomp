// Candidate for 0x00870FE0 D3DDriver::D3DBatchIndex::~D3DBatchIndex. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
namespace Graphics { class MemoryFootprintTally; }

// Batch's published header embeds older dependency definitions. Keep those
// private to that header so its verified base layout is preserved.
// Give the unidentified resource-footprint slot its known name and signature.
#define _purecall(...) CollectResourceFootprint(Graphics::MemoryFootprintTally*)
#define Token BatchHeaderToken
#define IMemoryFootprint BatchHeaderIMemoryFootprint
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token
#undef _purecall

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    virtual ~D3DBatch();
    virtual void SetElementCount(unsigned count);
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();
    virtual void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk70;
    int unk74;
    int unk78;
};
}

// FUNCTION: 0x00870FE0
D3DDriver::D3DBatchIndex::~D3DBatchIndex()
{
}
