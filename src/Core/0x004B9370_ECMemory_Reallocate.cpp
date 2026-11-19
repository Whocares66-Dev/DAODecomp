namespace ECPrivate {
struct Pool {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void* vf14(void* ptr, unsigned int size);
    virtual void vf18();
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual bool vf3C(void* ptr);
    char pad0[0xd4];
    int poolId;
};
}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    ECPrivate::Pool* FindPoolContaining(void* ptr);
    static bool __cdecl EnsureInitialized();
    static unsigned int __cdecl GetBlockSize(void* ptr);
    static void* __cdecl Reallocate(void* ptr, unsigned int size);
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B9370
void* __cdecl ECMemory::Reallocate(void* ptr, unsigned int size)
{
    void* result = 0;
    if (g_memoryManager == 0) {
        if (!ECMemory::EnsureInitialized()) {
            return 0;
        }
    }
    if (ECMemory::GetBlockSize(ptr) == size) {
        return ptr;
    }
    ECPrivate::Pool* pool = g_memoryManager->FindPoolContaining(ptr);
    if (pool != 0) {
        result = pool->vf14(ptr, size);
    }
    return result;
}
