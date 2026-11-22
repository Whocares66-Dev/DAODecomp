#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)

// Batch.h still carries embedded declarations of these shared bases.
// Isolate those legacy declarations from the verified standalone headers.
#define Token BatchHeaderToken
#define IMemoryFootprint BatchHeaderIMemoryFootprint
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token

namespace Graphics {
class MemoryFootprintTally;

class IndexStream {
public:
    virtual ~IndexStream();
    virtual void slot1();
    virtual void slot2();
    virtual void slot3();
    virtual void slot4();
    virtual void CollectResourceFootprint(MemoryFootprintTally* tally);
};
}

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    virtual ~D3DBatch();
    virtual void GetMemoryFootprint(int* a, int* b);
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad1C[(0x6C - sizeof(D3DBatch)) / 4];
    Graphics::IndexStream* indexStream;   // 0x6C
    int unk70;
    int unk74;
    int unk78;

    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

// FUNCTION: 0x00870F20
void D3DDriver::D3DBatchIndex::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    D3DDriver::D3DBatch::CollectResourceFootprint(tally);
    indexStream->CollectResourceFootprint(tally);
}
