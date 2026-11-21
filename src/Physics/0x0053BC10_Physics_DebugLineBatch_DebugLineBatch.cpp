// Candidate for 0x0053BC10 Physics::DebugLineBatch::DebugLineBatch.

#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
#include "GraphicsStructures/VertexElement.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

namespace GraphicsStructures {

unsigned int __cdecl GetVertexStride(void* elements);
}

void* operator_new(unsigned int size);

namespace Math {
struct Vector4f { float x, y, z, w; };
}

namespace std {
template<class T> class vector {
public:
    int pad[4];
    vector(unsigned int count);
    void _Tidy() throw();
    ~vector() { _Tidy(); }
};
}

namespace Renderer {
class VertexStreamList {
public:
    void AddStream(unsigned int streamIndex, unsigned int unused, void* streams);
};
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
    cpuBuffer = operator_new(bufferBytes);
    typedef void* (__thiscall *Fn54)(void*, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int, unsigned int);
    typedef void* (__thiscall *Fn68)(void*, void*, unsigned int, unsigned int, unsigned int, unsigned int, void*, unsigned int);
    vertexBuffer = ((Fn54)(*(void***)dev)[0x54 / 4])((void*)dev, 0, bufferBytes, 3, 1, 0, 0);
    std::vector<Math::Vector4f> vec(0);
    ((Renderer::VertexStreamList*)this)->AddStream((unsigned int)vertexBuffer, vertexStride, &vec);
    vertexDeclaration = ((Fn68)(*(void***)device)[0x68 / 4])(device, &vec, 5000, 3, 0, 0, elems, 1);
}
