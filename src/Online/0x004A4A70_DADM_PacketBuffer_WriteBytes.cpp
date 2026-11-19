// Candidate for 0x004A4A70 DADM::PacketBuffer::WriteBytes. Check: python tools/daocheck.py <this file>

#include <string.h>

namespace DADM {
class PacketBuffer {
public:
    int unk0;
    unsigned char* cursor;   // +4
    int unk8;
    int consumed;            // +0xc
    void WriteBytes(void* src, unsigned int length);
};
}

// FUNCTION: 0x004A4A70
namespace DADM {
void PacketBuffer::WriteBytes(void* src, unsigned int length) {
    memcpy(cursor, src, length);
    cursor += length;
    consumed += length;
}
}
