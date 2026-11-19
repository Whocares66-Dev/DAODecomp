#include <string.h>
#include <stddef.h>

void* operator_new(unsigned int size);  // 0x00413660
void * __cdecl memset(void*dst, int value, size_t count);

namespace GraphicsStructures {
class ByteBuffer {
public:
    ByteBuffer(size_t size = 0);
    ~ByteBuffer();
    int unk0;
    int unk4;
};
}

using namespace GraphicsStructures;

// FUNCTION: 0x0057CBE0
ByteBuffer::ByteBuffer(size_t size)
{
    unk0 = 0;
    unk4 = (int)size;
    if (size > 0) {
        void* p = operator_new(size);
        if (p != 0) {
            memset(p, 0, size);
        } else {
            p = 0;
        }
        unk0 = (int)p;
    }
}
