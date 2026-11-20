#include <windows.h>

class GMutex {
public:
    int unk0[7];
    void Lock();
    void Unlock();
};

class GWaitCondition {
public:
    int unk0[4];
    void NotifyAll();
};

class GWaitable {
public:
    class HandlerArray {
    public:
        volatile LONG RefCount;
        void CallWaitHandlers();
        void Release();
    };
    int unk0;
    int unk4;
    int unk8;
    int unkC;
    HandlerArray* pHandlers;
};

class GEvent : public GWaitable {
public:
    int pad14;
    volatile bool state;
    volatile bool stateWait;
    GMutex mutex;
    GWaitCondition waitCondition;
    void SetEvent();
};

// FUNCTION: 0x00418060
void GEvent::SetEvent()
{
    mutex.Lock();
    state = true;
    stateWait = false;
    waitCondition.NotifyAll();
    GWaitable::HandlerArray* h = pHandlers;
    GWaitable::HandlerArray* p = 0;
    if (h) {
        InterlockedExchangeAdd((LONG*)h, 1);
        p = h;
    }
    mutex.Unlock();
    if (p) {
        p->CallWaitHandlers();
        p->Release();
    }
}
