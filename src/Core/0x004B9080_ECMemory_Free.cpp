namespace ECPrivate {
struct Pool {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* ptr);
};
}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    ECPrivate::Pool* FindPoolContaining(void* ptr);
    static bool __cdecl EnsureInitialized();
    static void __cdecl Free(void* p);
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B9080
void __cdecl ECMemory::Free(void* p)
{
    if (p != 0) {
        if (g_memoryManager == 0) {
            if (!EnsureInitialized()) {
                return;
            }
        }
        ECPrivate::Pool* pool = g_memoryManager->FindPoolContaining(p);
        if (pool != 0) {
            pool->vf18(p);
        }
    }
}
