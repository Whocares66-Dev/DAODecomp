#include <string.h>

namespace Physics {

class MemoryReadStream {
public:
    int pad0[2];
    unsigned char* cursor;   // +0x8
    void readBuffer(void* dst, unsigned int size);
};

}

// FUNCTION: 0x0083A5F0
void Physics::MemoryReadStream::readBuffer(void* dst, unsigned int size)
{
    memcpy(dst, this->cursor, size);
    this->cursor += size;
}
