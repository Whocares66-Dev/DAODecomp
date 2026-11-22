// Candidate for 0x00871050 D3DDriver::D3DBatch::D3DBatch.

#include "Graphics/IMemoryFootprint.h"  // verified class header (tools/adopt.py)
#include "General/Token.h"  // verified class header (tools/adopt.py)

// Batch.h supplies its own base layouts. In particular its Token is only
// a vptr, unlike the standalone General::Token which contains TokenInner.
#define Token BatchTokenBase
#define IMemoryFootprint BatchMemoryFootprintBase
#include "Graphics/Batch.h"  // verified class header (tools/adopt.py)
#undef IMemoryFootprint
#undef Token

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
    virtual void SetElementCount(unsigned count);
    virtual void SetFirstVertex(unsigned v);
    virtual void AddVertexStream(void* stream, unsigned number, unsigned offset, unsigned stride, bool clear);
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
