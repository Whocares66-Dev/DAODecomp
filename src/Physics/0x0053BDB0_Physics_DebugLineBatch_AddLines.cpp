#include "Physics/DebugLineBatch.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"
#include "Math/Vector4f.h"
#include "dao_x87.h"
#include <string.h>

// FUNCTION: 0x0053BDB0
void Physics::DebugLineBatch::AddLines(unsigned int lineCount, void* vertices, void* colours)
{
    if (lineCount != 0) {
        unsigned int total = usedLines + lineCount;
        if (bufferBytes <= vertexStride * total * 2) {
            GrowBuffer(total);
            Graphics::GraphicsDriver* drv = Graphics::GetSubmitDriver();
            drv->DestroyBatch(reinterpret_cast<Graphics::Batch*>(vertexDeclaration));
            drv->DestroyStream(reinterpret_cast<Graphics::RenderStream*>(vertexBuffer));
            vertexDeclaration = 0;
            vertexBuffer = 0;
            vertexBuffer = device->CreateVertexStream(0, bufferBytes, 3, 1, false, false);
            GraphicsStructures::VertexElement elems[3];
            FillVertexElements(elems);
            ECBase::ECDynArray<Renderer::VertexStreamEntry> streams(0);
            reinterpret_cast<Renderer::VertexStreamList*>(this)->AddStream(
                reinterpret_cast<unsigned int>(vertexBuffer), vertexStride, &streams);
            int count = DAO_FloatToInt((float)((float)((usedLines + lineCount) * 2) * 1.4140000343322754));
            vertexDeclaration = device->CreateBatchWithPrimitive(&streams, count, 3, 0, 0, reinterpret_cast<int>(elems), 1);
        }
        const Math::Vector4f* verts = reinterpret_cast<const Math::Vector4f*>(vertices);
        const unsigned int* cols = reinterpret_cast<const unsigned int*>(colours);
        unsigned int* out = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(cpuBuffer) + usedLines * vertexStride * 2);
        for (unsigned int i = 0; i < lineCount * 2; ++i) {
            memcpy(out, verts, 3 * sizeof(float));
            out[3] = *cols;
            out = reinterpret_cast<unsigned int*>(reinterpret_cast<char*>(out) + vertexStride);
            ++verts;
            if (i & 1) {
                ++cols;
            }
        }
        usedLines += lineCount;
    }
}
