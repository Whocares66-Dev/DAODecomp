#include <string.h>
namespace Physics {
class DebugLineBatch {
public:
    int pad0[8];
    unsigned int vertexStride;
    int pad24;
    unsigned int bufferBytes;
    void* cpuBuffer;
    int pad30[2];
    unsigned int usedLines;
    void GrowBuffer(unsigned int count);
};
}
// FUNCTION: 0x0053BB40
void Physics::DebugLineBatch::GrowBuffer(unsigned int count)
{
    if (count > usedLines) {
        unsigned int bytes = (unsigned int)((float)(vertexStride * count * 2) * 1.4140000343322754);
        void* dst = ::operator new(bytes);
        if (usedLines > 0)
            memcpy(dst, cpuBuffer, vertexStride * usedLines * 2);
        ::operator delete(cpuBuffer);
        bufferBytes = bytes;
        cpuBuffer = dst;
    }
}

