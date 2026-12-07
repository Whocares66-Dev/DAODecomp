#pragma once
#include "Multithreading/Mutex.h"

namespace Multithreading
{
}

namespace Graphics
{
class VertexRenderStream;
class IndexRenderStream;
} // namespace Graphics

namespace GraphicsStructures
{
class VertexPool
{
  public:
    virtual ~VertexPool(); // slot 0, 0x005626C0
    virtual void Lock() = 0;
    // slot 2: returns a byte (ParticleVertexPool::Unlock 0x00562500 and
    // SplatObjectVertexPool::Unlock 0x00562640 both end `mov al, 1`)
    virtual bool Unlock() = 0;
    VertexPool();
    Multithreading::Mutex mutex; // +0x4
    Graphics::VertexRenderStream *vertexBuffer; // +0x24 the vertex buffer
    Graphics::IndexRenderStream *indexBuffer;   // +0x28 the index buffer
    unsigned int vertexStride;   // +0x2C the vertex stride
    void *lockedVertices;        // +0x30 the locked vertices, or 0
};
} // namespace GraphicsStructures
