// The original translation unit of the object 0x0053BA00..0x0053BF50 (tools/tu_map.py), functions in exe order
// (tools/tu_restore.py).

#include "PCH/PhysicsPCH.h"
#include "Graphics/PrimitiveType.h"
#include "Physics/DebugLineBatch.h"
#include "Graphics/LockFlags.h"
#include "Graphics/ResourceUsage.h"
#include "Graphics/MaterialObjectInstance.h"
#include "ECBase/ECString.h"
#include <string.h>
#include "Graphics/GraphicsDriver.h"
#include "Graphics/Batch.h"
#include "Graphics/VertexRenderStream.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "D3DDriver/D3DGraphicsDriverManager.h"
#include <windows.h>
#include "Math/Vector4f.h"
#include "Math/Vector3f.h"
#include "dao_x87.h"

static inline bool SelectSemanticNamed(Graphics::MaterialObjectInstance *m, const ECBase::ECString &name)
{
    return m->SelectSemantic(&name);
}

// FUNCTION: 0x0053BA00
void Physics::DebugLineBatch::FillVertexElements(GraphicsStructures::VertexElement *out)
{
    out[0].stream = 0;
    out[0].offset = 0;
    out[0].type = D3DDECLTYPE_FLOAT3;
    out[0].usage = D3DDECLUSAGE_POSITION;
    out[0].usageIndex = 0;
    out[0].method = 0;
    out[1].stream = 0;
    out[1].offset = 0xc;
    out[1].type = D3DDECLTYPE_D3DCOLOR;
    out[1].usage = D3DDECLUSAGE_COLOR;
    out[1].usageIndex = 0;
    out[1].method = 0;
    out[2].stream = -1;
}

// FUNCTION: 0x0053BA50
void Physics::DebugLineBatch::Clear()
{
    this->usedLines = 0;
}

// FUNCTION: 0x0053BA60
void Physics::DebugLineBatch::Draw(Graphics::MaterialObjectInstance *materialInstance, Renderer::RenderContext *context)
{
    if (usedLines != 0)
    {
        unsigned int count = vertexStride * usedLines * 2;
        void *dst = device->LockBuffer(vertexBuffer, 0, count, Graphics::LockDiscard);
        memcpy(dst, cpuBuffer, count);
        device->UnlockBuffer(vertexBuffer);
        unsigned int lines = usedLines * 2;
        SelectSemanticNamed(materialInstance, L"Default");
        vertexDeclaration->SetElementCount(lines);
        materialInstance->Render(vertexDeclaration, context, 1);
    }
}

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
void Physics::DebugLineBatch::AddStream(Graphics::VertexRenderStream *stream, unsigned int stride,
                                        ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams)
{
    Renderer::VertexStreamEntry entry;
    entry.stream = stream;
    entry.stride = stride;
    entry.number = 0;
    entry.byteOffset = 0;
    streams->push_back(entry);
}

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
    vertexBuffer =
        driver->CreateVertexStream(0, bufferBytes, Graphics::UsageDynamic | Graphics::UsageWriteOnly, 1, false, false);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> vec(0);
    AddStream(vertexBuffer, vertexStride, &vec);
    vertexDeclaration = device->CreateBatchWithPrimitive(&vec, 5000, Graphics::PrimitiveLineList, 0, 0, elems, 1);
}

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
void Physics::DebugLineBatch::AddLines(unsigned int lineCount, Vector3f *vertices, unsigned int *colours)
{
    if (lineCount != 0)
    {
        unsigned int total = usedLines + lineCount;
        if (bufferBytes <= vertexStride * total * 2)
        {
            GrowBuffer(total);
            Graphics::GraphicsDriver *drv = Graphics::GetSubmitDriver();
            drv->DestroyBatch(vertexDeclaration);
            drv->DestroyStream(vertexBuffer);
            vertexDeclaration = 0;
            vertexBuffer = 0;
            vertexBuffer = device->CreateVertexStream(0, bufferBytes, Graphics::UsageDynamic | Graphics::UsageWriteOnly,
                                                      1, false, false);
            GraphicsStructures::VertexElement elems[3];
            FillVertexElements(elems);
            ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
            AddStream(vertexBuffer, vertexStride, &streams);
            int count = DAO_FloatToInt((float)((float)((usedLines + lineCount) * 2) * 1.4140000343322754));
            vertexDeclaration =
                device->CreateBatchWithPrimitive(&streams, count, Graphics::PrimitiveLineList, 0, 0, elems, 1);
        }
        const Vector3f *verts = vertices;
        const unsigned int *cols = colours;
        char *out = static_cast<char *>(cpuBuffer) + usedLines * vertexStride * 2;
        for (unsigned int i = 0; i < lineCount * 2; ++i)
        {
            memcpy(out, verts, 3 * sizeof(float));
            memcpy(out + 3 * sizeof(float), cols, sizeof(*cols));
            out += vertexStride;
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
