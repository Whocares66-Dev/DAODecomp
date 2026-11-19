namespace ECPrivate {
struct Pool {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void* vf10(unsigned int size, int a, int b, int file);
    virtual void vf14();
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
    char pad0[0xf0];
    int unkF4;
};
}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    static bool s_poolFallbackEnabled;
    static bool __cdecl EnsureInitialized();
    static void* __cdecl Allocate(unsigned int size, int param2);
    void* FindPoolById(int id);
    static unsigned int __cdecl GetCurrentPoolId();
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B92C0
void* __cdecl ECMemory::Allocate(unsigned int size, int param2)
{
    void* result = 0;
    if (g_memoryManager == 0) {
        if (!ECMemory::EnsureInitialized()) {
            return 0;
        }
    }
    if (size == 0) {
        return 0;
    }
    unsigned int id = ECMemory::GetCurrentPoolId() & 0xffff;
    ECPrivate::Pool* pool = (ECPrivate::Pool*)g_memoryManager->FindPoolById(id);
    if (pool != 0) {
        result = pool->vf10(size, 0x7fffffff, 0x7fffffff, param2);
        if (result == 0 && ECMemory::s_poolFallbackEnabled) {
            int state = pool->unkF4;
            if (state == 1 || state == 0) {
                pool = (ECPrivate::Pool*)g_memoryManager->FindPoolById(0);
                result = pool->vf10(size, 0x7fffffff, 0x7fffffff, param2);
            }
        }
    }
    return result;
}
