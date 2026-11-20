#include <windows.h>
class GMutex { public: int pad[7]; void Lock(); void Unlock(); };
class GWaitCondition { public: void NotifyAll(); };
class GWaitable { public: class HandlerArray { public: long refs; void CallWaitHandlers(); void Release(); }; };
class GSemaphore {
public:
    int pad0[4];
    GWaitable::HandlerArray* handlers;
    int pad14[2];
    volatile int unk1C;
    GMutex mutex;
    GWaitCondition condition;
    int operator-=(int value);
};
// FUNCTION: 0x00417950
int GSemaphore::operator-=(int value) {
    mutex.Lock();
    if (unk1C - value >= 0) unk1C -= value;
    else unk1C = 0;
    condition.NotifyAll();
    GWaitable::HandlerArray* array = handlers;
    GWaitable::HandlerArray* held = 0;
    if (array) {
        InterlockedExchangeAdd(&array->refs, 1);
        held = array;
    }
    mutex.Unlock();
    if (held) held->CallWaitHandlers();
    int result = unk1C;
    if (held) held->Release();
    return result;
}
