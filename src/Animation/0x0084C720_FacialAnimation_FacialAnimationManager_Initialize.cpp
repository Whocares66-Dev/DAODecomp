// Candidate for 0x0084C720 FacialAnimation::FacialAnimationManager::Initialize.

namespace Multithreading {
class ScopedLock {
public:
    int pad0[2];
    ScopedLock(void* mutex, bool lockNow);
    ~ScopedLock();
    bool Lock(int timeout);
};
}

namespace OC3Ent {
namespace Face {
class FxMemoryAllocationPolicy {
public:
    int pad0[5];
    FxMemoryAllocationPolicy(int a, int b, void* allocFn, void* allocDbgFn, void* freeFn);
    ~FxMemoryAllocationPolicy();
};
void __cdecl FxSDKStartup(FxMemoryAllocationPolicy* policy);
}
}

namespace FacialAnimation {
class FacialAnimationManager {
public:
    char pad0[5];
    unsigned char flag5;
    char pad6[0xa8 - 6];
    int mutexA8;
    static unsigned int s_allocatedBytes;
    static void* __cdecl Allocate(unsigned int size);
    static void* __cdecl AllocateDebug(unsigned int size);
    static void __cdecl Free(void* p, unsigned int size);
    bool Initialize();
};
}

unsigned int FacialAnimation::FacialAnimationManager::s_allocatedBytes;

// FUNCTION: 0x0084C720
bool FacialAnimation::FacialAnimationManager::Initialize()
{
    if (flag5 != 1) {
        Multithreading::ScopedLock lock((void*)&mutexA8, false);
        lock.Lock(-1);
        s_allocatedBytes = 0;
        OC3Ent::Face::FxMemoryAllocationPolicy policy(2, 1, (void*)Allocate, (void*)AllocateDebug, (void*)Free);
        OC3Ent::Face::FxSDKStartup(&policy);
        flag5 = 1;
    }
    return true;
}
