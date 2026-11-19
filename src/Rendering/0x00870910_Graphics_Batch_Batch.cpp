// Candidate for 0x00870910 Graphics::Batch::~Batch. Check: python tools/daocheck.py <this file>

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
    ~BatchMember();
};
}

namespace Graphics {
class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    virtual ~Batch();
    int unk8;
    Graphics::BatchMember member0C;
};
}

// FUNCTION: 0x00870910
Graphics::Batch::~Batch()
{
}
