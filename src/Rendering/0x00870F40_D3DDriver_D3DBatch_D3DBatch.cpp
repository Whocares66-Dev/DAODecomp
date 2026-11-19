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

class Batch : public General::Token, public IMemoryFootprint {
public:
    virtual ~Batch();
};
}

namespace std {
template <class T>
struct vector {
    int pad[4];
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace D3DDriver {
class VertexDecl {
public:
    virtual ~VertexDecl();
};

class D3DBatch : public Graphics::Batch {
public:
    char pad0[0x14];
    VertexDecl* vertexDeclaration;   // +0x1c
    std::vector<void*> vertexStreams;     // +0x20
    std::vector<void*> streamNumbers;  // +0x30
    std::vector<void*> streamOffsets;  // +0x40
    std::vector<void*> streamStrides;  // +0x50
    virtual ~D3DBatch();
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x00870F40
D3DDriver::D3DBatch::~D3DBatch()
{
    delete vertexDeclaration;
}
