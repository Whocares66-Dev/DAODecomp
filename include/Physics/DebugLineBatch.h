#pragma once
// Drafted by tools/gen_headers.py for Physics::DebugLineBatch: verify and fix;
// every line is from what matched files prove. sizeof 0x3C (structs.csv /
// matched files), 0 virtual slots own, 0 overrides.
#include <stddef.h>
#include "Multithreading/Mutex.h"
struct Vector3f;
namespace Renderer
{
class RenderContext;
struct VertexStreamEntry;
} // namespace Renderer
namespace ECBase
{
template <class T> class ECDynArray;
}
namespace Graphics
{
class MaterialObjectInstance;
class GraphicsDriver;
class VertexRenderStream;
class Batch;
}
namespace GraphicsStructures
{
class VertexElement;
}

namespace Physics
{
class DebugLineBatch
{
  public:
    void Clear();                                                    // 0x0053BA50
    DebugLineBatch(Graphics::GraphicsDriver *driver);                // 0x0053BC10
    void Draw(Graphics::MaterialObjectInstance *materialInstance, Renderer::RenderContext *context);                // 0x0053BA60
    void FillVertexElements(GraphicsStructures::VertexElement *out); // 0x0053BA00
    static Physics::DebugLineBatch *Get();                           // 0x0053BD30
    static DebugLineBatch *s_instance;                               // 0x00C318E4 (address library ID 100566;
                                                                     // Get reads it at 0x0053BD52)
    void GrowBuffer(unsigned int count);                             // 0x0053BB40
    // 0x0053BBE0: appends {stream, 0, 0, stride} to streams; this is unused (both
    // callers, the constructor and AddLines, pass the batch in ecx)
    void AddStream(void *stream, unsigned int stride, ECBase::ECDynArray<Renderer::VertexStreamEntry> *streams);
    void AddLines(unsigned int lineCount, Vector3f *vertices,
                  unsigned int *colours); // 0x0053BDB0

    Multithreading::Mutex mutex; // +0x0: the constructor builds it with Mutex(true, 0) 0x004CB280
    unsigned int vertexStride;   // +0x20 structs.csv
    Graphics::VertexRenderStream *vertexBuffer;        // +0x24
    unsigned int bufferBytes;    // +0x28 structs.csv
    void *cpuBuffer;             // +0x2C
    // +0x30: the graphics driver: the constructor calls its CreateVertexStream
    // (slot 0x54) and CreateBatchWithPrimitive (slot 0x68)
    Graphics::GraphicsDriver *device; // +0x30 structs.csv
    Graphics::Batch *vertexDeclaration;        // +0x34
    unsigned int usedLines;           // +0x38 structs.csv
};
} // namespace Physics
typedef char Physics__DebugLineBatch_off_mutex[offsetof(Physics::DebugLineBatch, mutex) == 0x0 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexStride[offsetof(Physics::DebugLineBatch, vertexStride) == 0x20 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexBuffer[offsetof(Physics::DebugLineBatch, vertexBuffer) == 0x24 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_bufferBytes[offsetof(Physics::DebugLineBatch, bufferBytes) == 0x28 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_cpuBuffer[offsetof(Physics::DebugLineBatch, cpuBuffer) == 0x2C ? 1 : -1];
typedef char Physics__DebugLineBatch_off_device[offsetof(Physics::DebugLineBatch, device) == 0x30 ? 1 : -1];
typedef char Physics__DebugLineBatch_off_vertexDeclaration[offsetof(Physics::DebugLineBatch, vertexDeclaration) == 0x34
                                                               ? 1
                                                               : -1];
typedef char Physics__DebugLineBatch_off_usedLines[offsetof(Physics::DebugLineBatch, usedLines) == 0x38 ? 1 : -1];
typedef char Physics__DebugLineBatch_size[sizeof(Physics::DebugLineBatch) == 0x3C ? 1 : -1];
