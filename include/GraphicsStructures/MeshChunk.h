#pragma once
#include "dao_vc8_intrin.h"
#include <new>
#include <string.h>
#include <stddef.h>
#include <xmmintrin.h>
#include "Math/Sphere.h"
#include "GraphicsStructures/VertexElement.h"
#include "Graphics/IMemoryFootprint.h"
#pragma intrinsic(_ReadWriteBarrier)
namespace std {
class wstring {
public:
    int pad[7];
    wstring();
    ~wstring();
};
}
inline Graphics::IMemoryFootprint::~IMemoryFootprint() {}
namespace Math {
struct __declspec(align(16)) Matrix4x4f { __m128 rows[4]; };
class CollisionObject {
public:
    __forceinline CollisionObject() {}
    virtual ~CollisionObject() { _ReadWriteBarrier(); }
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C() = 0;
    virtual bool FUN_004D31C0(void*, void*, void*, void*, void*) = 0;
    virtual void SetMatrixA(void*);
    virtual void SetMatrixB(void*);
    void* operator=(void*);
    Matrix4x4f matA_10, inv_50, matA_90, inv_D0;
};
class AABB : public CollisionObject {
public:
    // The base slot is _purecall; AABB slot 4 points to 0x004D31C0.
    // The address library currently attributes that implementation to the base.
    __forceinline AABB() {
        f110 = 0.0; f114 = 0.0; f118 = 0.0;
        f120 = 0.0; f124 = 0.0; f128 = 0.0;
        f130 = 0.0; f134 = 0.0; f138 = 0.0;
    }
    virtual void vf0C();
    virtual bool FUN_004D31C0(void*, void*, void*, void*, void*);
    float f110, f114, f118;
    int pad11C;
    float f120, f124, f128;
    int pad12C;
    float f130, f134, f138;
};
}
namespace GraphicsStructures {
template<class Index> struct MeshChunk_data {
    VertexElement* vertexElements;
    unsigned int vertexSize, unk28, indexCount, unk30, indexFormat;
    Index* indexData;
    void* vertexData;
    unsigned int unk40, unk44, unk48, vertexCount, unk50, unk54;
    __declspec(align(16)) int boundingSphere[0x30/4];
    Math::AABB bounds;
    __forceinline ~MeshChunk_data() {
        ::operator delete(vertexElements);
        delete[] indexData;
        ::operator delete(vertexData);
    }
};
typedef MeshChunk_data<unsigned short> MeshData16;
typedef MeshChunk_data<unsigned int> MeshData32;
unsigned int __cdecl CountVertexElements(void*);
class MeshChunk : public Graphics::IMemoryFootprint {
public:
    MeshChunk();
    virtual ~MeshChunk();
    virtual void GetMemoryFootprint(int*, int*);
    unsigned int GetVertexDataSize();
    unsigned int GetIndexDataSize();
    void SetBounds(const void*, const void*);
    void GetBounds(void*, void*);
    std::wstring name;                      // +0x04
    VertexElement* vertexElements;          // +0x20
    unsigned int vertexSize, unk28, indexCount, unk30, indexFormat;
    void* indexData;                        // +0x38, 16 or 32 bit indices
    void* vertexData;                       // +0x3C
    unsigned int unk40, unk44, unk48, vertexCount, unk50, unk54;
    int pad58[2];
    Math::Sphere boundingSphere;            // +0x60
    // Constructed explicitly and destroyed through the index-width data view.
    // Raw storage prevents a second automatic construction/destruction.
    __declspec(align(16)) int bounds[0x140/4]; // +0x90, in-place Math::AABB
    bool hasBounds;                         // +0x1D0
};
}
