#include "Multithreading/ScopedLock.h"  // verified class header (tools/adopt.py)
namespace Multithreading {

}

extern void* g_memoryManager;

struct ECMemory {
    static bool s_poolFallbackEnabled;
    static void SetPoolFallback(bool enabled);
};

// FUNCTION: 0x004B8BE0
void ECMemory::SetPoolFallback(bool enabled)
{
    Multithreading::ScopedLock lock(g_memoryManager, false);
    lock.Lock(-1);
    s_poolFallbackEnabled = enabled;
}
