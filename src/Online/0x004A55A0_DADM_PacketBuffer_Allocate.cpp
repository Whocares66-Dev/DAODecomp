#include <string.h>

void* __cdecl operator_new(unsigned int size);

namespace DADM {
class PacketBuffer {
public:
    bool Allocate(unsigned int size);
    void Free();
    void *data;   // +0
    int unk4;
    unsigned int size;   // +8
    int unkC;
};
}

// FUNCTION: 0x004A55A0
bool DADM::PacketBuffer::Allocate(unsigned int size)
{
    Free();
    void *dst = operator_new(size);
    data = dst;
    this->size = size;
    unk4 = (int)dst;
    unkC = 0;
    if (dst == 0) {
        return false;
    }
    memset(dst, 0, size);
    return true;
}
