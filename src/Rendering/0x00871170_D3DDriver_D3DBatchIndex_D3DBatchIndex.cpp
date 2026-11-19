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
    D3DBatch(int a, int b, int c, int d, int e, int f);
    virtual ~D3DBatch();
};
}

namespace D3DDriver {
class D3DBatchIndex : public D3DDriver::D3DBatch {
public:
    D3DBatchIndex(int p1, int p2, int p3, int p4, int p5, int p6, int p7, int p8);
    virtual ~D3DBatchIndex();
    virtual void GetMemoryFootprint(int* a, int* b);
    int pad0C[(0x70 - 0x0C) / 4];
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
