namespace General {
class Token {
public:
    virtual ~Token();
};
}

namespace Graphics {
class MemoryFootprintTally;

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

namespace Graphics {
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
    int pad0C[(0x6C - 0x0C) / 4];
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
