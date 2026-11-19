// Candidate for 0x00871050 D3DDriver::D3DBatch::D3DBatch.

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

class Batch : public General::Token, public Graphics::IMemoryFootprint {
public:
    Batch(int a, bool b);
    char pad0[0x14];
};
}

namespace std {
template<class T> class vector {
public:
    vector(int a);
    ~vector();
    char pad[0x10];
};
}

namespace D3DDriver {
class D3DBatch : public Graphics::Batch {
public:
    D3DBatch(int a1, unsigned a2, unsigned a3, unsigned a4, void* a5, bool a6);
    virtual ~D3DBatch();
    virtual void GetMemoryFootprint(int* a, int* b);
    void* vertexDeclaration;
    std::vector<unsigned> vertexStreams;
    std::vector<unsigned> streamNumbers;
    std::vector<unsigned> streamOffsets;
    std::vector<unsigned> streamStrides;
    unsigned firstVertex;
    unsigned primitiveCount;
    unsigned primitiveType;
};
}

// FUNCTION: 0x00871050
D3DDriver::D3DBatch::D3DBatch(int a1, unsigned a2, unsigned a3, unsigned a4, void* a5, bool a6)
    : Graphics::Batch(a1, a6), vertexStreams(0), streamNumbers(0), streamOffsets(0), streamStrides(0)
{
    primitiveCount = a2;
    primitiveType = a3;
    firstVertex = a4;
    vertexDeclaration = a5;
}
