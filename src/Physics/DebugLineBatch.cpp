// The original translation unit of the object 0x0053BA00..0x0053BF50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "Physics/DebugLineBatch.h"
#include "MaterialObjectRef.h"
#include "ECBase/ECString.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include "Math/Vector4f.h"
#include "dao_x87.h"

typedef void *(__thiscall *MapFn)(void *self, void *vb, unsigned offset, unsigned size, unsigned flags);

typedef void(__thiscall *UnmapFn)(void *self, void *vb);

typedef void(__thiscall *SizeFn)(void *self, unsigned n);

typedef void(__thiscall *DrawFn)(void *self, void *decl, void *context, int flags);

extern "C" void *__cdecl memcpy(void *dst, const void *src, unsigned count);

static __forceinline bool SelectSemanticNamed(MaterialObjectRef *m, const ECBase::ECString &name)
{
    return m->SelectSemantic((void *)&name);
}

namespace GraphicsStructures
{
unsigned int __cdecl GetVertexStride(void *elements);

}

template <> void std::vector<Renderer::VertexStreamEntry>::push_back(const Renderer::VertexStreamEntry &);

// FUNCTION: 0x0053BA00
void Physics::DebugLineBatch::FillVertexElements(GraphicsStructures::VertexElement *out)
{
    out[0].stream = 0;
    out[0].offset = 0;
    out[0].type = 2;
    out[0].usage = 0;
    out[0].usageIndex = 0;
    out[0].method = 0;
    out[1].stream = 0;
    out[1].offset = 0xc;
    out[1].type = 4;
    out[1].usage = 10;
    out[1].usageIndex = 0;
    out[1].method = 0;
    out[2].stream = -1;
}

// From src/Physics/0x0053BA50_Physics_DebugLineBatch_Clear.cpp
// FUNCTION: 0x0053BA50
void Physics::DebugLineBatch::Clear()
{
    this->usedLines = 0;
}

// From src/Physics/0x0053BA60_Physics_DebugLineBatch_Draw.cpp
// FUNCTION: 0x0053BA60
void Physics::DebugLineBatch::Draw(void *materialInstance, void *context)
{
    if (usedLines != 0)
    {
        unsigned int count = vertexStride * usedLines * 2;
        void *dst = ((MapFn)(*(int **)device)[0x158 / 4])(device, vertexBuffer, 0, count, 1);
        memcpy(dst, cpuBuffer, count);
        ((UnmapFn)(*(int **)device)[0x15c / 4])(device, vertexBuffer);
        unsigned int lines = usedLines * 2;
        SelectSemanticNamed((MaterialObjectRef *)materialInstance, L"Default");
        ((SizeFn)(*(int **)vertexDeclaration)[2])(vertexDeclaration, lines);
        ((DrawFn)(*(int **)materialInstance)[2])(materialInstance, vertexDeclaration, context, 1);
    }
}

// From src/Physics/0x0053BB40_Physics_DebugLineBatch_GrowBuffer.cpp
// FUNCTION: 0x0053BB40
void Physics::DebugLineBatch::GrowBuffer(unsigned int count)
{
    if (count > usedLines)
    {
        unsigned int bytes = (unsigned int)((float)(vertexStride * count * 2) * 1.4140000343322754);
        void *dst = ::operator new(bytes);
        if (usedLines > 0)
            memcpy(dst, cpuBuffer, vertexStride * usedLines * 2);
        ::operator delete(cpuBuffer);
        bufferBytes = bytes;
        cpuBuffer = dst;
    }
}

// FUNCTION: 0x0053BBE0
void Renderer::VertexStreamList::AddStream(unsigned int stream, unsigned int stride, void *streams)
{
    VertexStreamEntry entry;
    entry.stream = reinterpret_cast<void *>(stream);
    entry.stride = stride;
    entry.offset = 0;
    entry.unk8 = 0;
    static_cast<ECBase::ECDynArray<VertexStreamEntry> *>(streams)->push_back(entry);
}

// From src/Physics/0x0053BC10_Physics_DebugLineBatch_DebugLineBatch.cpp
// FUNCTION: 0x0053BC10
Physics::DebugLineBatch::DebugLineBatch(Graphics::GraphicsDriver *driver) : mutex(true, 0)
{
    usedLines = 0;
    device = driver;
    GraphicsStructures::VertexElement elems[3];
    FillVertexElements(elems);
    vertexStride = GraphicsStructures::GetVertexStride(elems);
    bufferBytes = vertexStride * 5000;
    cpuBuffer = ::operator new(bufferBytes);
    vertexBuffer = driver->CreateVertexStream(0, bufferBytes, 3, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> vec(0);
    ((Renderer::VertexStreamList *)this)->AddStream((unsigned int)vertexBuffer, vertexStride, &vec);
    vertexDeclaration = device->CreateBatchWithPrimitive(&vec, 5000, 3, 0, 0, (int)elems, 1);
}

// From src/Physics/0x0053BD30_Physics_DebugLineBatch_Get.cpp
// FUNCTION: 0x0053BD30
Physics::DebugLineBatch *Physics::DebugLineBatch::Get()
{
    if (s_instance == 0)
    {
        DebugLineBatch *p = new DebugLineBatch(D3DDriver::D3DGraphicsDriverManager::Get()->GetCurrentDriver());
        s_instance = p;
    }
    return s_instance;
}

// FUNCTION: 0x0053BDB0
void Physics::DebugLineBatch::AddLines(unsigned int lineCount, void *vertices, void *colours)
{
    if (lineCount != 0)
    {
        unsigned int total = usedLines + lineCount;
        if (bufferBytes <= vertexStride * total * 2)
        {
            GrowBuffer(total);
            Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
            drv->DestroyBatch(reinterpret_cast<Graphics::Batch *>(vertexDeclaration));
            drv->DestroyStream(reinterpret_cast<Graphics::RenderStream *>(vertexBuffer));
            vertexDeclaration = 0;
            vertexBuffer = 0;
            vertexBuffer = device->CreateVertexStream(0, bufferBytes, 3, 1, false, false);
            GraphicsStructures::VertexElement elems[3];
            FillVertexElements(elems);
            ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
            reinterpret_cast<Renderer::VertexStreamList *>(this)->AddStream(
                reinterpret_cast<unsigned int>(vertexBuffer), vertexStride, &streams);
            int count = DAO_FloatToInt((float)((float)((usedLines + lineCount) * 2) * 1.4140000343322754));
            vertexDeclaration =
                device->CreateBatchWithPrimitive(&streams, count, 3, 0, 0, reinterpret_cast<int>(elems), 1);
        }
        const Math::Vector4f *verts = reinterpret_cast<const Math::Vector4f *>(vertices);
        const unsigned int *cols = reinterpret_cast<const unsigned int *>(colours);
        unsigned int *out =
            reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(cpuBuffer) + usedLines * vertexStride * 2);
        for (unsigned int i = 0; i < lineCount * 2; ++i)
        {
            memcpy(out, verts, 3 * sizeof(float));
            out[3] = *cols;
            out = reinterpret_cast<unsigned int *>(reinterpret_cast<char *>(out) + vertexStride);
            ++verts;
            if (i & 1)
            {
                ++cols;
            }
        }
        usedLines += lineCount;
    }
}

Physics::DebugLineBatch *Physics::DebugLineBatch::s_instance;
