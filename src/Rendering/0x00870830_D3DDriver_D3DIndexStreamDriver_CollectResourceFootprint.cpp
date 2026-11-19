// Candidate for 0x00870830 D3DDriver::D3DIndexStreamDriver::CollectResourceFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct IDirect3DIndexBuffer9;

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DIndexBuffer9* buffer, unsigned int size);
};
}

namespace D3DDriver {
class D3DIndexStreamDriver {
public:
    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);

    int pad0[7];                        // 0x00..0x1B
    unsigned int size;                  // 0x1C
    int pad1[5];                        // 0x20..0x33
    IDirect3DIndexBuffer9* indexBuffer; // 0x34
};
}

// FUNCTION: 0x00870830
void D3DDriver::D3DIndexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    tally->Add(indexBuffer, size);
}
