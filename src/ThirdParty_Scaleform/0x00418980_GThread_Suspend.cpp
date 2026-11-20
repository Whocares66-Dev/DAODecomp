#include <windows.h>
class GThread {
public:
    int pad0[6];
    volatile unsigned int flags;
    volatile LONG unk1C;
    int unk20;
    HANDLE unk24;
    bool Suspend();
};

// FUNCTION: 0x00418980
bool GThread::Suspend()
{
    if ((flags & 1) && SuspendThread(unk24) != 0xffffffff) {
        InterlockedExchangeAdd(&unk1C, 1);
        return true;
    }
    return false;
}
