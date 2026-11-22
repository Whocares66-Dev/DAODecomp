#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)
// Isolate Batch's embedded base declarations from the standalone headers.
#define Token BatchToken
#define IMemoryFootprint BatchMemoryFootprint
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token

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
    VertexDecl* vertexDeclaration;   // +0x1c
    std::vector<void*> vertexStreams;     // +0x20
    std::vector<void*> streamNumbers;  // +0x30
    std::vector<void*> streamOffsets;  // +0x40
    std::vector<void*> streamStrides;  // +0x50
    virtual ~D3DBatch();
    virtual void SetElementCount(unsigned count);
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);
    virtual void GetMemoryFootprint(int* a, int* b);
};
}

// FUNCTION: 0x00870F40
D3DDriver::D3DBatch::~D3DBatch()
{
    delete vertexDeclaration;
}
