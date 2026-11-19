namespace ECPrivate {

struct Pool {
    virtual int vf00();
    virtual int vf04();
    virtual int vf08();
    virtual int vf0C();
    virtual int vf10();
    virtual int vf14();
    virtual int vf18();
    virtual int vf1C();
    virtual int vf20();
    virtual int vf24();
    virtual int vf28();
    virtual int vf2C();
    virtual int vf30();
    virtual int vf34();
    char pad0[0x54 - 4];
    int unk54;
    char pad1[0xd8 - 0x58];
    int unkD8;
    int unkDC;
    int unkE0;
};

}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    static bool __cdecl Statistics(int* a, int* b, int* c, int poolId);
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B9140
bool __cdecl ECMemory::Statistics(int* a, int* b, int* c, int poolId)
{
    bool result = false;
    *a = 0;
    *b = 0;
    if (poolId == -1) {
        for (unsigned i = 0; i < 4; ++i) {
            if (g_memoryManager->pools[i] != 0 && g_memoryManager->pools[i]->unkD8 != 0) {
                *b += g_memoryManager->pools[i]->unkE0;
                *a += g_memoryManager->pools[i]->vf34();
                result = true;
            }
        }
        return result;
    }
    if ((unsigned)poolId < 4) {
        if (g_memoryManager->pools[poolId] != 0 && g_memoryManager->pools[poolId]->unkD8 != 0) {
            *b = g_memoryManager->pools[poolId]->unkE0;
            *a += g_memoryManager->pools[poolId]->vf34();
            if (c != 0) {
                *c = (int)&g_memoryManager->pools[poolId]->unk54;
            }
            result = true;
        }
    }
    return result;
}
