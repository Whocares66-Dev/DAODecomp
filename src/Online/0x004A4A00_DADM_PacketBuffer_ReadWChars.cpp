// Candidate for 0x004A4A00 DADM::PacketBuffer::ReadWChars.

#include <string.h>

namespace DADM {
class PacketBuffer {
public:
    int unk0;
    unsigned char* cursor;   // +4
    int unk8;
    int consumed;            // +0xc
    void ReadWChars(void* dest, unsigned int count);
};
}

// FUNCTION: 0x004A4A00
namespace DADM {
void PacketBuffer::ReadWChars(void* dest, unsigned int count) {
    unsigned int bytes = count * 2;
    memcpy(dest, cursor, bytes);
    cursor += bytes;
    consumed += bytes;
}
}
