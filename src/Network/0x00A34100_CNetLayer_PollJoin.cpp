#include <windows.h>

DWORD FUN_0041E870();

#include <CNetLayer.h>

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
