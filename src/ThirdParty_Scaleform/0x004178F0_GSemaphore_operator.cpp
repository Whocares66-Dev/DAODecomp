#include <windows.h>
class GMutex { public: int pad[7]; void Lock(); void Unlock(); };
class GWaitCondition { public: void Notify(); };
class GWaitable { public: class HandlerArray { public: LONG refs; void CallWaitHandlers(); void Release(); }; };
class GSemaphore {
public:
    int pad0[4];
    GWaitable::HandlerArray* handlers;
    int pad14[2];
    volatile int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    int operator--(int);
};
// FUNCTION: 0x004178F0
int GSemaphore::operator--(int) {
    mutex.Lock();
    if (unk1C > 0) --unk1C;
    condition.Notify();
    GWaitable::HandlerArray* h = handlers;
    GWaitable::HandlerArray* held = 0;
    if (h) { InterlockedExchangeAdd(&h->refs, 1); held = h; }
    mutex.Unlock();
    if (held) held->CallWaitHandlers();
    int result = unk1C;
    if (held) held->Release();
    return result;
}

