#include <stddef.h>

__forceinline void* operator new(size_t, void* p) { return p; }
__forceinline void operator delete(void*, void*) {}

namespace ECPrivate {
class Pool {
public:
    Pool();
    bool FormatArena();
    void* Allocate(unsigned int size, unsigned int tagB, unsigned int tagA, int alignShift);
    char pad0[0x120];
};

class BlockPool {
public:
    bool FormatArena();
    char pad0[0xE0];
    unsigned int unkE0;
    char pad1[0xEC - 0xE4];
    unsigned int unkEC;
    char pad2[0x120 - 0xF0];
    int subPoolCount;
    Pool* subPools;
};
}

// FUNCTION: 0x004BB8C0
bool ECPrivate::BlockPool::FormatArena()
{
    Pool* self = (Pool*)this;
    if (self->Pool::FormatArena())
    {
        subPoolCount = unkE0 / unkEC;
        subPools = (Pool*)self->Pool::Allocate(subPoolCount * 0x120, 4, 6, -1);
        if (subPools != 0)
        {
            for (int i = 0; i < subPoolCount; ++i)
            {
                new (&subPools[i]) Pool();
            }
            return true;
        }
    }
    return false;
}
