#include <intrin.h>
#include <new>
#include <string.h>
#include <stddef.h>
#pragma intrinsic(_ReadWriteBarrier)

namespace std {
class wstring {
    int pad0[7];
public:
    ~wstring();
};
}

#include "Math/Sphere.h"
#include "GraphicsStructures/VertexElement.h"
inline Math::Sphere::~Sphere() {}

namespace Math {
struct __declspec(align(16)) Matrix4x4f {
    Vector4f rows[4];
};

class CollisionObject {
public:
    virtual ~CollisionObject() {
        // Keep the bounds vftable store ahead of the name cleanup.
        _ReadWriteBarrier();
    }
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool IntersectSegment(void*, void*, void*, void*, void*) = 0;
    virtual void SetMatrixA(void*);
    virtual void SetMatrixB(void*);

    Matrix4x4f matA_10, inv_50, matA_90, inv_D0;
};

class AABB : public CollisionObject {
public:
    virtual void vf0C();
    virtual bool IntersectSegment(void*, void*, void*, void*, void*);
    Vector4f min, max, center;
};
}

#include "Graphics/IMemoryFootprint.h"
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}

namespace GraphicsStructures {
template<class Index>
struct MeshChunk_data {
    VertexElement* vertexElements;
    unsigned int vertexSize, unk28, indexCount, unk30, indexFormat;
    Index* indexData;
    void* vertexData;
    unsigned int unk40, unk44, unk48, vertexCount, unk50, unk54;
    Math::Sphere boundingSphere;
    Math::AABB bounds;

    __forceinline ~MeshChunk_data() {
        ::operator delete(vertexElements);
        delete[] indexData;
        ::operator delete(vertexData);
    }
};

typedef MeshChunk_data<unsigned short> MeshData16;
typedef MeshChunk_data<unsigned int> MeshData32;

class MeshChunk : public Graphics::IMemoryFootprint {
public:
    virtual ~MeshChunk();
    virtual void GetMemoryFootprint(int* size, int* extra);

    std::wstring name;
    // Both index widths use the same in-place layout.
    __declspec(align(16)) unsigned char data[sizeof(MeshData32)];
    bool hasBounds;
};

typedef char IndexLayoutsAgree[(sizeof(MeshData16) == sizeof(MeshData32)) ? 1 : -1];
typedef char IndexFormatAt34[(offsetof(MeshChunk, data) + offsetof(MeshData32, indexFormat) == 0x34) ? 1 : -1];
typedef char BoundsAt90[(offsetof(MeshChunk, data) + offsetof(MeshData32, bounds) == 0x90) ? 1 : -1];
typedef char HasBoundsAt1D0[(offsetof(MeshChunk, hasBounds) == 0x1D0) ? 1 : -1];
typedef char MeshChunkSize[(sizeof(MeshChunk) == 0x1E0) ? 1 : -1];
}

// FUNCTION: 0x0057E4E0
GraphicsStructures::MeshChunk::~MeshChunk()
{
    // Read the common format field before selecting the typed view.
    unsigned int format;
    memcpy(&format, data + offsetof(MeshData32, indexFormat), sizeof(format));
    if (format == 0)
        reinterpret_cast<MeshData16*>(data)->~MeshData16();
    else
        reinterpret_cast<MeshData32*>(data)->~MeshData32();
}

