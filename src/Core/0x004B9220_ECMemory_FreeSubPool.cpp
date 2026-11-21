#include "Multithreading/Mutex.h"  // verified class header (tools/adopt.py)
namespace ECPrivate {
struct Pool {
    virtual void vf00();
    virtual void vf04();
    virtual void vf08();
    virtual void vf0C();
    virtual void vf10();
    virtual void vf14();
    virtual void vf18(void* ptr);
    virtual void vf1C();
    virtual void vf20();
    virtual void vf24();
    virtual void vf28();
    virtual void vf2C();
    virtual void vf30();
    virtual void vf34();
    virtual void vf38();
    virtual void vf3C();
    virtual void vf40();
    virtual void vf44();
    virtual void vf48();
    virtual void vf4C();
    virtual void vf50(int id);
    char pad0[0xd4];
    int unkD8;
};
}

namespace Multithreading {



class ScopedLock {
public:
    char unk0;
    Mutex* mutex;
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};

}

struct ECMemory {
    char pad0[0x4c0];
    ECPrivate::Pool* pools[4];

    void* FindPoolById(int id);
    static void __cdecl FreeSubPool(unsigned int id);
};

extern ECMemory* g_memoryManager;

// FUNCTION: 0x004B9220
void __cdecl ECMemory::FreeSubPool(unsigned int id)
{
    if (id != 0xffffffff) {
        Multithreading::ScopedLock lock(g_memoryManager, false);
        lock.Lock(-1);
        ECPrivate::Pool* pool = (ECPrivate::Pool*)g_memoryManager->FindPoolById((unsigned short)id);
        if (pool != 0 && pool->unkD8 != 0) {
            pool->vf50(id);
        }
    }
}
