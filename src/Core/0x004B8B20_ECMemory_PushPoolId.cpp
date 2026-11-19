// Candidate for 0x004B8B20 ECMemory::PushPoolId.

struct ECMemoryThreadBlock {
    int pad0[2];
    unsigned int ids[32];
    unsigned int count;
};

namespace ECMemory {
    extern __declspec(thread) ECMemoryThreadBlock tlsBlock;
    void PushPoolId(unsigned int id);
}

// FUNCTION: 0x004B8B20
void __cdecl ECMemory::PushPoolId(unsigned int id)
{
    if (id != 0xffffffff) {
        unsigned int n = ECMemory::tlsBlock.count;
        if (n < 0x20) {
            ECMemory::tlsBlock.ids[n] = id;
            ECMemory::tlsBlock.count = n + 1;
        }
    }
}
