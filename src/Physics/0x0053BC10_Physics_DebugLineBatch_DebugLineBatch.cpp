#include "Physics/DebugLineBatch.h"
#include "Graphics/GraphicsDriver.h"
#include "GraphicsStructures/VertexElement.h"
#include "Renderer/VertexStreamList.h"

namespace GraphicsStructures {
unsigned int __cdecl GetVertexStride(void* elements);
}

// FUNCTION: 0x0053BC10
Physics::DebugLineBatch::DebugLineBatch(Graphics::GraphicsDriver* driver) : mutex(true, 0)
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
    ((Renderer::VertexStreamList*)this)->AddStream((unsigned int)vertexBuffer, vertexStride, &vec);
    vertexDeclaration = device->CreateBatchWithPrimitive(&vec, 5000, 3, 0, 0, (int)elems, 1);
}
