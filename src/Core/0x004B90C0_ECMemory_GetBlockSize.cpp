namespace ECPrivate {
struct Pool {
    unsigned int GetRequestedSize(void* ptr);
};
}

struct ECMemory {
    ECPrivate::Pool* FindPoolContaining(void* ptr);
    static unsigned int __cdecl GetBlockSize(void* ptr);
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B90C0
unsigned int __cdecl ECMemory::GetBlockSize(void* ptr)
{
    unsigned int size = 0;
    if (ptr == 0) {
        return 0;
    }
    if (g_memoryManager == 0) {
        return 0;
    }
    ECPrivate::Pool* pool = g_memoryManager->FindPoolContaining(ptr);
    if (pool != 0) {
        size = pool->GetRequestedSize(ptr);
    }
    return size;
}
