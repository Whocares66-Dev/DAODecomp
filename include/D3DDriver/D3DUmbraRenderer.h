#pragma once

#include <windows.h>
#include <d3d9.h>
#include <vector>
#include <hash_map>
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "Renderer/IUmbraRenderer.h"
#include "Math/VectorUA4f.h"
#include "Umbra/Commander.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"

extern int DAT_00c140fc;

// Layout of the query map's list nodes and list subobject.
struct QNode
{
    QNode *next;
    QNode *prev;
    unsigned int key;
    IDirect3DQuery9 *value;
};
struct QueryHead
{
    void *unk0;
    QNode *listHead;
    unsigned int count;
};

namespace D3DDriver
{

struct Vec3
{
    int x, y, z;
};
struct Vec4
{
    float x, y, z, w;
};
struct Quad4i
{
    int x, y, z, w;
};
struct DebugLine
{
    union {
        Vec4 from;
        struct
        {
            Vec3 from3;
            int pad0;
        };
    };
    union {
        Vec4 to;
        struct
        {
            Vec3 to3;
            int pad1;
        };
    };
    union {
        struct
        {
            unsigned int c0, c1, c2, c3;
        };
        Vec3 color;
        Quad4i c;
    };
    __forceinline DebugLine &operator=(const DebugLine &other)
    {
        ((Math::VectorUA4f *)&from)->Math::VectorUA4f::VectorUA4f((const void *)&other.from);
        ((Math::VectorUA4f *)&to)->Math::VectorUA4f::VectorUA4f((const void *)&other.to);
        c = other.c;
        return *this;
    }
};
struct LinePair
{
    Vec3 a, b;
};
struct D3DMatrix
{
    float _11, _12, _13, _14;
    float _21, _22, _23, _24;
    float _31, _32, _33, _34;
    float _41, _42, _43, _44;
};
} // namespace D3DDriver

namespace D3DDriver
{
class D3DUmbraRenderer : public Renderer::IUmbraRenderer
{
  public:
    struct DebugLine : D3DDriver::DebugLine
    {
        __forceinline DebugLine &operator=(const DebugLine &other)
        {
            D3DDriver::DebugLine::operator=(other);
            return *this;
        }
    };
    D3DUmbraRenderer(void *device, void *driver);
    virtual ~D3DUmbraRenderer();
    virtual bool CreateQuery(int key);
    virtual void DestroyQuery(int key);
    virtual void BeginQuery(int key);
    virtual int EndQuery(int key);
    virtual bool GetQueryResult(int key, void *data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(void *query);
    virtual void SetCamera(void *unused, void *projection, void *eye, void *target, void *up);
    virtual void DrawLine(void *from, void *to, void *color);
    virtual void FlushLines();

    void CreatePositionVertexDeclaration();
    void ReleaseResources(int a1);
    void RecreateQueries(int unused);

    IDirect3DDevice9 *device;                            // +0x04
    IDirect3DVertexDeclaration9 *vertexDeclaration;      // +0x08
    // The query map's hash parameters: the key is its own hash, ordered as a signed int.
    struct QueryHashCompare
    {
        enum
        {
            bucket_size = 4,
            min_buckets = 8
        };
        size_t operator()(int key) const
        {
            return key;
        }
        bool operator()(int a, int b) const
        {
            return a < b;
        }
    };
    typedef ECBase::ECHashMap<int, IDirect3DQuery9 *, QueryHashCompare> QueryMap;
    QueryMap queries;                                    // +0x0c
    ECBase::ECDynArray<DebugLine> debugLines;             // +0x3c
    D3DGraphicsDriver *driver;                           // +0x4c
    DWORD savedRenderStates[8];                          // +0x50
};
} // namespace D3DDriver

