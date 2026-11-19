// Candidate for 0x00870890 Graphics::Batch::Batch.

namespace General {
class Token {
public:
    virtual ~Token() {}
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint() {}
    virtual void GetMemoryFootprint(int* a, int* b) = 0;
};
}

namespace Graphics {
class BatchMember {
public:
    BatchMember();
    ~BatchMember();
    int unk0[3];
};
}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    Batch(int a, bool b);
    virtual ~Batch();
    int unk8;
    Graphics::BatchMember member0C;
    bool indexed;
};
}

// FUNCTION: 0x00870890
Graphics::Batch::Batch(int a, bool b)
    : unk8(a), indexed(b)
{
}
