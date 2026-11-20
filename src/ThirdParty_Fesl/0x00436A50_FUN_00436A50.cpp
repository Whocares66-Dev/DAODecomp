#include <string.h>
#include <stddef.h>

class FeslBuffer {
public:
    int unk0;
    unsigned char* data;
    int pad8[256];
    unsigned int limit;
    int unk40c;
    unsigned int offset;
    int error;
    void Write(void* src, size_t count);
};

// FUNCTION: 0x00436A50
void FeslBuffer::Write(void* src, size_t count)
{
    if (count != 0) {
        if (offset + count > limit) {
            error = -1004;
            return;
        }
        memcpy(src, data + offset, count);
        offset += count;
    }
}





