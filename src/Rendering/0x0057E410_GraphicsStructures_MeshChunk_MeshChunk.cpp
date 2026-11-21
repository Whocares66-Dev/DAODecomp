#include "Math/Sphere.h"  // verified class header (tools/adopt.py)
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}

namespace Math {


class AABB {
public:
    AABB() {
        f110 = 0.0;
        f114 = 0.0;
        f118 = 0.0;
        f120 = 0.0;
        f124 = 0.0;
        f128 = 0.0;
        f130 = 0.0;
        f134 = 0.0;
        f138 = 0.0;
    }
    virtual ~AABB();
    int pad0[0x110 / 4 - 1];
    float f110;
    float f114;
    float f118;
    int pad11C;
    float f120;
    float f124;
    float f128;
    int pad12C;
    float f130;
    float f134;
    float f138;
};
}

namespace Graphics {
class IMemoryFootprint {
public:
    virtual ~IMemoryFootprint();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b) = 0;
};
}

namespace GraphicsStructures {
class MeshChunk : public Graphics::IMemoryFootprint {
public:
    MeshChunk();
    virtual ~MeshChunk();
    virtual void GetMemoryFootprint(unsigned int* a, unsigned int* b);
    std::wstring name;                 // +0x04
    void* vertexElements;              // +0x20
    unsigned int vertexSize;           // +0x24
    unsigned int unk28;                // +0x28
    unsigned int indexCount;           // +0x2C
    int pad30;                         // +0x30
    unsigned int indexFormat;          // +0x34
    void* indexData;                   // +0x38
    void* vertexData;                  // +0x3C
    unsigned int unk40;                // +0x40
    unsigned int unk44;                // +0x44
    unsigned int unk48;                // +0x48
    unsigned int vertexCount;          // +0x4C
    unsigned int unk50;                // +0x50
    unsigned int unk54;                // +0x54
    int pad58[(0x60 - 0x58) / 4];
    int boundingSphere[0x30 / 4];      // +0x60
    int bounds[0x140 / 4];             // +0x90
    bool hasBounds;                    // +0x1D0
};
}

// FUNCTION: 0x0057E410
GraphicsStructures::MeshChunk::MeshChunk()
{
    vertexElements = 0;
    vertexSize = 0;
    unk28 = 0;
    indexCount = 0;
    indexData = 0;
    vertexData = 0;
    unk40 = 0;
    unk44 = 0;
    unk48 = 0;
    vertexCount = 0;
    unk50 = 0;
    unk54 = 1;
    ((Math::Sphere*)boundingSphere)->Math::Sphere::Sphere();
    ((Math::AABB*)bounds)->Math::AABB::AABB();
    hasBounds = false;
}
