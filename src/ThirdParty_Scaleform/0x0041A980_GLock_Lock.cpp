#include <windows.h>
class GLock {
public:
    volatile LONG unk0;
    int unk4;
    HANDLE volatile unk8;
    int unkC;
    int unk10;
    void FUN_0041A920(unsigned int threadId);
    void Lock();
};
// FUNCTION: 0x0041A980
void GLock::Lock() {
    DWORD threadId = GetCurrentThreadId();
    if (threadId != unk0) {
        if (unk0 != 0 || InterlockedCompareExchange(&unk0, threadId, 0) != 0)
            FUN_0041A920(threadId);
    }
    ++unk10;
}
