// Candidate for 0x00870F00 D3DDriver::D3DBatchIndex::GetMemoryFootprint. Check: python tools/daocheck.py <this file>
// Put the declarations it needs above (classes, callees, globals), then the function.

namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~Batch();
    int unk8;
};
}

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    virtual ~D3DBatch();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    virtual ~D3DBatchIndex();
    virtual void GetMemoryFootprint(int* a, int* b);
    int unk70;
    int unk74;
    int unk78;
};
}

// FUNCTION: 0x00870F00
void D3DDriver::D3DBatchIndex::GetMemoryFootprint(int* a, int* b)
{
    D3DDriver::D3DBatch::GetMemoryFootprint(a, b);
    *a += 0x10;
}
