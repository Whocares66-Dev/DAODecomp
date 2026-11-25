// Candidate for 0x0053BC10 Physics::DebugLineBatch::DebugLineBatch.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
#include "Renderer/VertexStreamList.h"
namespace Multithreading {

}

namespace GraphicsStructures {

unsigned int __cdecl GetVertexStride(void* elements);
}

namespace Physics {
class DebugLineBatch {
public:
    Multithreading::Mutex mutex;
    unsigned int vertexStride;
    void* vertexBuffer;
    unsigned int bufferBytes;
    void* cpuBuffer;
    void* device;
    void* vertexDeclaration;
    unsigned int usedLines;
    DebugLineBatch(int device);
    void FillVertexElements(void* out);
};
}

// FUNCTION: 0x0053BC10
Physics::DebugLineBatch::DebugLineBatch(int dev) : mutex(true, 0)
{
    usedLines = 0;
    device = (void*)dev;
    GraphicsStructures::VertexElement elems[3];
    FillVertexElements(elems);
    vertexStride = GraphicsStructures::GetVertexStride(elems);
    bufferBytes = vertexStride * 5000;
    cpuBuffer = ::operator new(bufferBytes);
    typedef void* (__thiscall *Fn54)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    typedef void* (__thiscall *Fn68)(void*, void*, unsigned int, unsigned int, unsigned int, unsigned int, void*, unsigned int);
    vertexBuffer = ((Fn54)(*(void***)dev)[0x54 / 4])((void*)dev, 0, bufferBytes, 3, 1, 0, 0);
    ECBase::ECDynArray<Renderer::VertexStreamEntry> vec(0);
    ((Renderer::VertexStreamList*)this)->AddStream((unsigned int)vertexBuffer, vertexStride, &vec);
    vertexDeclaration = ((Fn68)(*(void***)device)[0x68 / 4])(device, &vec, 5000, 3, 0, 0, elems, 1);
}
