#include <windows.h>
namespace DirtySDK {
struct NetCrit { int unk0; unsigned int unk4; int unk8; CRITICAL_SECTION crit; };
extern NetCrit g_netCrit;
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
