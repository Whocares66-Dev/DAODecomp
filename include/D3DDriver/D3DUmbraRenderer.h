#pragma once

#include <windows.h>
#include <d3d9.h>
#include <vector>
#include <hash_map>
// The state cache declares its own VC8 vector and iterator layouts.
#define vector D3DStateCacheVector
#define _Vector_const_iterator D3DStateCacheConstIterator
#define _Vector_iterator D3DStateCacheIterator
#include "D3DDriver/D3DStateCache.h"
#undef _Vector_iterator
#undef _Vector_const_iterator
#undef vector
#include "Renderer/IUmbraRenderer.h"
#include "Math/VectorUA4f.h"

extern int DAT_00c140fc;

namespace Umbra { namespace Commander {
struct OcclusionQuery {
    void* getVertices();
    void* getTriangles();
    unsigned int getTriangleCount();
    unsigned int getVertexCount();
};
} }

// Layout of the query map's list nodes and list subobject.
struct QNode {
    QNode* next;
    QNode* prev;
    unsigned int key;
    IDirect3DQuery9* value;
};
struct QueryHead {
    void* unk0;
    QNode* listHead;
    unsigned int count;
};

namespace D3DDriver {

struct D3DDeviceStateCache : D3DStateCache {
    void DrawIndexedPrimitiveUP(unsigned int primitiveType, unsigned int minVertexIndex,
        unsigned int numVertices, unsigned int primitiveCount, void* indexData,
        unsigned int indexFormat, void* vertexData, unsigned int stride);
    void DrawPrimitiveUP(unsigned int primitiveType, unsigned int primitiveCount,
        void* vertexData, unsigned int stride);
};

class D3DGraphicsDriver {
public:
#define V10(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3(); virtual void n##4(); virtual void n##5(); virtual void n##6(); virtual void n##7(); virtual void n##8(); virtual void n##9();
    V10(a) V10(b) V10(c)
#undef V10
    virtual void d0(); virtual void d1(); virtual void d2(); virtual void d3();
    virtual void d4(); virtual void d5(); virtual void d6(); virtual void d7();
    virtual void d8();
    virtual void SetRenderState(unsigned int state, unsigned int value);
    char pad0[0x1ac - 4];
    D3DDeviceStateCache stateCache;
};

struct Vec3 { int x, y, z; };
struct Vec4 { float x, y, z, w; };
struct Quad4i { int x, y, z, w; };
__declspec(align(16)) struct DebugLine {
    union { Vec4 from; struct { Vec3 from3; int pad0; }; };
    union { Vec4 to; struct { Vec3 to3; int pad1; }; };
    union { struct { unsigned int c0, c1, c2, c3; }; Vec3 color; Quad4i c; };
    __forceinline DebugLine& operator=(const DebugLine& other) {
        ((Math::VectorUA4f*)&from)->Math::VectorUA4f::VectorUA4f((const void*)&other.from);
        ((Math::VectorUA4f*)&to)->Math::VectorUA4f::VectorUA4f((const void*)&other.to);
        c = other.c;
        return *this;
    }
};
struct LinePair { Vec3 a, b; };
struct D3DMatrix {
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};
}

namespace std {
template<> class vector<D3DDriver::DebugLine> {
public:
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
    void push_back(const D3DDriver::DebugLine& line);
    bool empty();
    void clear(bool freeStorage);

    void* proxy;
    D3DDriver::DebugLine* volatile first;
    D3DDriver::DebugLine* volatile last;
    D3DDriver::DebugLine* end;

    __forceinline unsigned int size() {
        D3DDriver::DebugLine* p = first;
        return p ? last - p : 0;
    }
    __forceinline D3DDriver::DebugLine& operator[](unsigned int i) {
        return i < size() ? first[i] : *(D3DDriver::DebugLine*)&DAT_00c140fc;
    }
};
}

namespace ECBase {
template<class K, class V>
class ECHashMap : public stdext::hash_map<K, V> {
public:
    ECHashMap() : defaultKey(0), defaultValue(0) {}
    struct Position {
        iterator current;
        bool valid;
    };
    __forceinline void First(Position& p) {
        if (empty()) {
            p.valid = false;
        } else {
            p.current = begin();
            p.valid = true;
        }
    }
    __forceinline const K& GetKey(const Position& p) const {
        return p.valid ? p.current->first : defaultKey;
    }
    __forceinline void Advance(Position& p) {
        if (p.valid) {
            ++p.current;
            if (p.current == end())
                p.valid = false;
        }
    }
    K defaultKey;
    V defaultValue;
};
}

namespace D3DDriver {
class D3DUmbraRenderer : public Renderer::IUmbraRenderer {
public:
    struct DebugLine : D3DDriver::DebugLine {
        __forceinline DebugLine& operator=(const DebugLine& other) {
            D3DDriver::DebugLine::operator=(other);
            return *this;
        }
    };
    D3DUmbraRenderer(void* device, void* driver);
    virtual ~D3DUmbraRenderer();
    virtual bool CreateQuery(unsigned int key);
    virtual void DestroyQuery(unsigned int key);
    virtual void BeginQuery(unsigned int key);
    virtual int EndQuery(unsigned int key);
    virtual bool GetQueryResult(unsigned int key, void* data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void* query);
    virtual void SetCamera(void* unused, void* projection, void* eye, void* target, void* up);
    virtual void DrawLine(void* from, void* to, void* color);
    virtual void FlushLines();

    void CreatePositionVertexDeclaration();
    void ReleaseResources(int a1);
    void RecreateQueries(int unused);

    IDirect3DDevice9* device;                       // +0x04
    IDirect3DVertexDeclaration9* vertexDeclaration; // +0x08
    ECBase::ECHashMap<unsigned int, void*> queries; // +0x0c
    std::vector<D3DDriver::DebugLine> debugLines;              // +0x3c
    D3DGraphicsDriver* driver;                     // +0x4c
    DWORD savedRenderStates[8];                    // +0x50
};
}
