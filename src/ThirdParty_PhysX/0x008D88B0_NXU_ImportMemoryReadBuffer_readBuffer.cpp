#include <string.h>

namespace NXU {

class ImportMemoryReadBuffer {
public:
    int unk0;
    unsigned char* cursor;   // +0x4
    void readBuffer(void* dst, unsigned int size);
};

}

// FUNCTION: 0x008D88B0
void NXU::ImportMemoryReadBuffer::readBuffer(void* dst, unsigned int size)
{
    memcpy(dst, this->cursor, size);
    this->cursor += size;
}
