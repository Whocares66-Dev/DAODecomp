#include "GraphicsStructures/SplatObject.h"
#include "Graphics/MaterialObjectManager.h" // verified class header (tools/adopt.py)

#include <vector>
#include <new>
#include <stdlib.h>
#include "GraphicsStructures/SplatObjectVertexPool.h"
#include "GraphicsStructures/EmitterSplatParameters.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include "Graphics/GraphicsDriver.h"
#include "Math/PointUA4f.h"

namespace Renderer
{
struct VertexStream
{
    unsigned int index, unk4, unk8, unkC;
};
} // namespace Renderer

template <> std::vector<Renderer::VertexStream>::vector(size_type);
template <> void std::vector<Renderer::VertexStream>::push_back(const Renderer::VertexStream &);
template <> __declspec(nothrow) void std::vector<Renderer::VertexStream>::_Tidy();

namespace D3DDriver
{
unsigned int GetVertexElementTypeSize(int);
}

namespace Stub
{
void __cdecl NoOp();
namespace Vector4One
{
extern int s_guard;
extern Math::PointUA4f s_vector;
} // namespace Vector4One
} // namespace Stub

// FUNCTION: 0x00541AE0
GraphicsStructures::EmitterSplatParameters::EmitterSplatParameters() : unk54(0.0f, 0.0f, 0.0f, 0.0f)
{
    unk04 = 0.0f;
    unk0c = 0;
    unk08 = 0.0f;
    unk10 = 0;
    unk14 = 0.0f;
    unk18 = 0.0f;
    if ((Stub::Vector4One::s_guard & 1) == 0)
    {
        Stub::Vector4One::s_guard |= 1;
        new (&Stub::Vector4One::s_vector) Math::PointUA4f(1.0f, 1.0f, 1.0f, 1.0f);
        atexit(Stub::NoOp);
    }
    unk54 = Stub::Vector4One::s_vector;
}

// From src/Rendering/0x00541BD0_GraphicsStructures_SplatObject_SplatObject.cpp
// FUNCTION: 0x00541BD0
GraphicsStructures::SplatObject::SplatObject(int unused, unsigned int w, unsigned int h, unsigned int d, void *vec4)
    : arr(0)
{
    const int *v = (const int *)vec4;
    colourMultiplier[0] = v[0];
    colourMultiplier[1] = v[1];
    colourMultiplier[2] = v[2];
    colourMultiplier[3] = v[3];
    Graphics::MaterialObjectManager *mgr = Graphics::MaterialObjectManager::Get();
    materialInstance = mgr->CreateInstance((void *)unused);
    vertexPool =
        new SplatObjectVertexPool((volatile unsigned int &)w, (volatile unsigned int &)h, (volatile unsigned int &)d);
    Renderer::VertexStream stride;
    stride.index = vertexPool->unk24;
    stride.unk4 = 0;
    stride.unk8 = 0;
    stride.unkC = 32;
    std::vector<Renderer::VertexStream> verts(0);
    verts.push_back(stride);
    VertexElement elems[4];
    elems[0].stream = 0;
    elems[0].unk8 = 2;
    elems[0].usage = 0;
    elems[0].usageIndex = 0;
    elems[0].unk14 = 0;
    elems[1].stream = 0;
    elems[1].unk8 = 3;
    elems[1].usage = 5;
    elems[1].usageIndex = 0;
    elems[1].unk14 = 0;
    elems[1].unk4 = D3DDriver::GetVertexElementTypeSize(2);
    elems[2].stream = 0;
    elems[2].unk8 = 4;
    elems[2].usage = 10;
    elems[2].usageIndex = 0;
    elems[2].unk14 = 0;
    elems[2].unk4 = elems[1].unk4 + D3DDriver::GetVertexElementTypeSize(elems[1].unk8);
    elems[3].stream = -1;
    Graphics::GraphicsDriver *driver = D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver();
    void *indices = reinterpret_cast<void *>(vertexPool->unk28);
    unk4 = driver->CreateIndexedBatch(indices, &verts, (w - 1) * (h - 1) * d * 6, 0, 0, 0, 0, elems, w * h * d, 0, 1);
}
