#include <windows.h>

class GMutex {
public:
    int pad[7];
    void Lock();
    void Unlock();
};

class GWaitCondition {
public:
    void Notify();
    void NotifyAll();
};

class GWaitable {
public:
    class HandlerArray {
    public:
        long refCount;
        void CallWaitHandlers();
        void Release();
    };
    int pad0[4];
    HandlerArray* handlers;
};

class GSemaphore {
public:
    int pad0[4];
    GWaitable::HandlerArray* handlers;
    int pad14;
    int count;
    volatile int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    bool ReleaseSemaphore(int n);
};

// FUNCTION: 0x00417870
bool GSemaphore::ReleaseSemaphore(int n) {
    if (n != 0) {
        mutex.Lock();
        if (unk1C - n >= 0)
            unk1C -= n;
        else
            unk1C = 0;
        if (n == 1)
            condition.Notify();
        else
            condition.NotifyAll();
        GWaitable::HandlerArray* h = handlers;
        GWaitable::HandlerArray* held = 0;
        if (h) {
            InterlockedExchangeAdd(&h->refCount, 1);
            held = h;
        }
        mutex.Unlock();
        if (held) {
            held->CallWaitHandlers();
            held->Release();
        }
    }
    return true;
}
