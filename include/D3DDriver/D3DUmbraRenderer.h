#pragma once

#include <windows.h>
#include <d3d9.h>
#include <vector>
#include <hash_map>
#include "D3DDriver/D3DStateCache.h"
#include "D3DDriver/D3DGraphicsDriver.h"
#include "Renderer/IUmbraRenderer.h"
#include "Math/VectorUA4f.h"
#include "Math/Vector3f.h"
#include "Math/Vector4f.h"
#include "Umbra/Matrix4x4.h"
#include "Umbra/Commander.h"
#include "ECBase/ECDynArray.h"
#include "ECBase/ECHashMap.h"

extern int DAT_00c140fc;

namespace D3DDriver
{
class D3DUmbraRenderer : public Renderer::IUmbraRenderer
{
  public:
    struct DebugLine
    {
        struct Color
        {
            float r, g, b, a;
            Color() : r(0.0f), g(0.0f), b(0.0f), a(0.0f)
            {
            }
        };
        Math::VectorUA4f from;
        Math::VectorUA4f to;
        Color color;
        ~DebugLine()
        {
        }
    };
    D3DUmbraRenderer(IDirect3DDevice9 *device, D3DGraphicsDriver *driver);
    virtual ~D3DUmbraRenderer();
    virtual bool CreateQuery(int key);
    virtual void DestroyQuery(int key);
    virtual void BeginQuery(int key);
    virtual int EndQuery(int key);
    virtual bool GetQueryResult(int key, int *data, bool flush);
    virtual void BeginBatch();
    virtual void EndBatch();
    virtual void DrawQuery(Umbra::Commander::OcclusionQuery *query);
    virtual void SetCamera(const Umbra::Matrix4x4 *cellToCamera, const Umbra::Matrix4x4 *projection, Math::Vector4f *eye,
                           Math::Vector4f *target, Math::Vector4f *up);
    virtual void DrawLine(const Vector3f *from, const Vector3f *to, const Math::Vector4f *color);
    virtual void FlushLines();

    void CreatePositionVertexDeclaration();
    void ReleaseResources(IDirect3DDevice9 *device);
    void RecreateQueries(IDirect3DDevice9 *device);

    IDirect3DDevice9 *device;                       // +0x04
    IDirect3DVertexDeclaration9 *vertexDeclaration; // +0x08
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
    QueryMap queries;                         // +0x0c
    ECBase::ECDynArray<DebugLine> debugLines; // +0x3c
    D3DGraphicsDriver *driver;                // +0x4c
    DWORD savedRenderStates[8];               // +0x50
};
} // namespace D3DDriver
