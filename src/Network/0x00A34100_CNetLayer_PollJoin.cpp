#include <windows.h>

DWORD FUN_0041E870();

class CNetLayer {
public:
    int pad0[0x431b8 / 4];
    int joinInProgress;
    int pad1[(0x431dc - 0x431bc) / 4];
    int joinResultReady;
    int joinResult;
    int joinStatus;
    int pad2[(0x431f0 - 0x431e8) / 4];
    unsigned int joinDeadlineTick;

    int PollJoin();
};

// FUNCTION: 0x00A34100
int CNetLayer::PollJoin()
{
    if (joinInProgress != 0) {
        if (joinResultReady == 1) {
            return joinResult;
        }
        DWORD now = FUN_0041E870();
        if (joinDeadlineTick <= now) {
            joinResultReady = 0;
            joinResult = 0;
            joinStatus = 7;
        } else {
            return 2;
        }
    }
    return 0;
}
