#include <string.h>

class FUN_00917730Owner {
public:
    int pad0[26];
    void* data;
    unsigned count;

    unsigned Read(void* dst, unsigned requested);
};

// FUNCTION: 0x00917730
unsigned FUN_00917730Owner::Read(void* dst, unsigned requested)
{
    unsigned count = this->count;
    if (dst != 0) {
        if (requested >= count)
            requested = count;
        count = requested;
        if (this->data != 0)
            memcpy(dst, this->data, count);
    }
    return count;
}
