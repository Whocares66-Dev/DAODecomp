#include <windows.h>
class GMutex;
class GMutex_AreadyLockedAcquireInterface {
public:
    GMutex* mutex;
    __forceinline GMutex_AreadyLockedAcquireInterface() : mutex(0) {}
    virtual ~GMutex_AreadyLockedAcquireInterface() throw();
};
class GMutexImpl {
public:
    HANDLE unk0;
    bool unk4;
    volatile int unk8;
    GMutex_AreadyLockedAcquireInterface unkC;
    GMutexImpl(GMutex*, bool);
};
// Initializes the OS mutex or semaphore and its acquire interface.
// FUNCTION: 0x00418160
GMutexImpl::GMutexImpl(GMutex* a, bool b) {
    unkC.mutex = a;
    unk4 = b;
    unk8 = 0;
    if (unk4) unk0 = CreateMutexA(0, 0, 0);
    else unk0 = CreateSemaphoreA(0, 1, 1, 0);
}
