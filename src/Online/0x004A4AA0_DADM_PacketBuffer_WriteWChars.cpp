#include <string.h>

namespace DADM {
class PacketBuffer {
public:
    void WriteWChars(void* src, unsigned int count);
    int unk0;
    int unk4;
    int unk8;
    int unkC;
};
}

extern "C" void* __cdecl memcpy(void* dst, const void* src, size_t count);

// FUNCTION: 0x004A4AA0
namespace DADM {
void PacketBuffer::WriteWChars(void* src, unsigned int count) {
    unsigned int n = count * 2;
    memcpy((void*)unk4, src, n);
    unk4 += n;
    unkC += n;
}
}
