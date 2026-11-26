#include <windows.h>
#include "DirtySDK/Socket.h"

namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; CRITICAL_SECTION crit; };
extern NetCrit g_netCrit;

namespace DirtySDK {
struct NetCrit { int unk0; unsigned int unk4; int unk8; CRITICAL_SECTION crit; };
extern NetCrit g_netCrit;

namespace DirtySDK {

// From src/ThirdParty_DirtySDK/0x00444A30_DirtySDK_NetCritKill.cpp
// FUNCTION: 0x00444A30
void NetCritKill(NetCrit* crit) {
    if (!crit) crit = &g_netCrit;
    crit->unk8 = 0;
    DeleteCriticalSection(&crit->crit);
}
}

// From src/ThirdParty_DirtySDK/0x00444B30_DirtySDK_NetCritLeave.cpp
// FUNCTION: 0x00444B30
void NetCritLeave(NetCrit* crit) {
    if (!crit) crit = &g_netCrit;
    if (crit->unk4 > 1) {
        --crit->unk4;
        return;
    }
    crit->unk0 = 0;
    crit->unk4 = 0;
    crit->unk8 = 0;
    LeaveCriticalSection(&crit->crit);
}
}

// From src/ThirdParty_DirtySDK/0x00448410_DirtySDK_SocketTranslateError.cpp
// FUNCTION: 0x00448410
static int SocketTranslateError(int result, int err) {
    if (result < 0) {
        if (err == 0x2733 || err == 0x3e5) {
            result = 0;
        } else if (err == 0x2743 || err == 0x2751) {
            result = -5;
        } else if (err == 0x2749) {
            result = -2;
        } else if (err == 0x274d) {
            result = -6;
        } else if (err == 0x2726) {
            result = -11;
        } else if (err == 0x2746) {
            result = -13;
        } else {
            result = -7;
        }
    }
    return result;
}

int SocketConnect(SocketRec* sock, const sockaddr* name, int nameLength) {
    return SocketTranslateError((int)sock, nameLength);
}

}
