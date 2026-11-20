#include <windows.h>
class GThread {
public:
    int pad0[6];
    volatile LONG unk18;
    volatile LONG unk1C;
    unsigned int unk20;
    HANDLE unk24;
    bool Resume();
};
// FUNCTION: 0x004188B0
bool GThread::Resume()
{
    if (unk18 & 1) {
        LONG count = InterlockedExchangeAdd(&unk1C, -1);
        if (count >= 1) {
            if (count == 1 && ResumeThread(unk24) == (DWORD)-1)
                return false;
            return true;
        }
    }
    return false;
}
