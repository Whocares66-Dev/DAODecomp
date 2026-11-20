#include <windows.h>
class GMutex { public: int unk0[7]; void Lock(); void Unlock(); };
class GWaitCondition { public: void Notify(); };
class GWaitable { public: class HandlerArray { public: LONG unk0; void CallWaitHandlers(); void Release(); }; };
class GEvent {
public:
    int unk0[4];
    GWaitable::HandlerArray* unk10;
    int unk14;
    volatile bool unk18;
    volatile bool unk19;
    GMutex mutex;
    GWaitCondition waitCondition;
    void PulseEvent();
};
// FUNCTION: 0x00417790
void GEvent::PulseEvent()
{
    mutex.Lock();
    unk18 = true;
    unk19 = true;
    waitCondition.Notify();
    GWaitable::HandlerArray* handlers = unk10;
    GWaitable::HandlerArray* held = 0;
    if (handlers) {
        InterlockedExchangeAdd(&handlers->unk0, 1);
        held = handlers;
    }
    mutex.Unlock();
    if (held) {
        held->CallWaitHandlers();
        held->Release();
    }
}
