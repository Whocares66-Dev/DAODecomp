// Candidate for 0x00870810 D3DDriver::D3DVertexStreamDriver::CollectResourceFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

struct IDirect3DVertexBuffer9;

namespace Graphics {
class MemoryFootprintTally {
public:
    void Add(IDirect3DVertexBuffer9* buffer, unsigned int size);
};
}

namespace D3DDriver {
class D3DVertexStreamDriver {
public:
    int pad0[7];                 // 0x00..0x1B
    unsigned int size;           // 0x1C
    int pad1[4];                 // 0x20..0x2F
    IDirect3DVertexBuffer9* vertexBuffer; // 0x30

    void CollectResourceFootprint(Graphics::MemoryFootprintTally* tally);
};
}

// FUNCTION: 0x00870810
void D3DDriver::D3DVertexStreamDriver::CollectResourceFootprint(Graphics::MemoryFootprintTally* tally)
{
    tally->Add(vertexBuffer, size);
}
