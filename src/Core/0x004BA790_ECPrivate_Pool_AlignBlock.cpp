#include <string.h>

namespace ECPrivate {

class Block {
public:
    void* __thiscall GetFooter(void* block);
    void __thiscall SetFooter(void* block, unsigned int size, unsigned int tag);
};

class Pool {
public:
    void* GetPreviousBlock(void* block);
    void GrowBlock(void* block, int delta);
    void* AlignBlock(void* block, unsigned int shift);
    char pad0[0x100];
};

}

// FUNCTION: 0x004BA790
void* ECPrivate::Pool::AlignBlock(void* block, unsigned int shift)
{
    void* footer = ((Block*)this)->GetFooter(block);
    unsigned int* dst;
    __int64 delta;
    __int64 mask = (int)((1 << shift) - 1);
    dst = (unsigned int*)((((unsigned int)block + (unsigned int)mask + 0x10) & ~(unsigned int)mask) - 0x10);
    int lo = (int)((unsigned int)dst - (unsigned int)block);
    delta = lo;
    if (delta != 0) {
        void* prev = this->GetPreviousBlock(block);
        memmove(dst, block, 0x10);
        *dst = *dst - (unsigned int)delta;
        ((Block*)this)->SetFooter(dst, *dst, *(unsigned int*)((char*)footer + 4));
        if (prev != 0) {
            this->GrowBlock(prev, (int)delta);
        }
        return dst;
    }
    return block;
}
