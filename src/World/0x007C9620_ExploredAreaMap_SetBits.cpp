// Candidate for 0x007C9620 ExploredAreaMap::SetBits.

#include <string.h>

class ExploredAreaMap {
public:
    char pad0[0x10];
    unsigned char* bits;
    int bitsSize;
    void SetBits(void* data, unsigned int size);
};

// FUNCTION: 0x007C9620
void ExploredAreaMap::SetBits(void* data, unsigned int size)
{
    if ((int)size == bitsSize) {
        memcpy(bits, data, size);
    }
}
