#include <windows.h>

extern int DAT_00B58E2C;
unsigned int FUN_0041E870();

class CNetLayerInternal {
public:
    int PollResolveHost();
    void GetResolvedAddress(unsigned int* outAddress);
};

class CNetLayer {
public:
    int pad0[2];
    CNetLayerInternal* internal;
    char pad1[0x431f4 - 0xc];
    int resolvingHost;
    int resolveFinished;
    int resolveResult;
    unsigned int resolveDeadlineTick;
    int PollResolveHost(void* outAddress);
};

// FUNCTION: 0x00A343A0
int CNetLayer::PollResolveHost(void* outAddress)
{
    if (resolvingHost == 0)
        return 0;
    unsigned int now = FUN_0041E870();
    if (resolveDeadlineTick <= now) {
        resolveFinished = 1;
        resolveResult = 0;
    }
    if (resolveFinished != 1) {
        if (internal->PollResolveHost() == DAT_00B58E2C)
            return 2;
        resolveFinished = 1;
        int r = internal->PollResolveHost();
        resolveResult = r;
        if (r == 1)
            internal->GetResolvedAddress((unsigned int*)outAddress);
    }
    return resolveResult;
}
