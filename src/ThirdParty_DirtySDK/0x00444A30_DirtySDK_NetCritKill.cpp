#include <windows.h>
namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; CRITICAL_SECTION crit; };
extern NetCrit g_netCrit;
// FUNCTION: 0x00444A30
void NetCritKill(NetCrit* crit) {
    if (!crit) crit = &g_netCrit;
    crit->unk8 = 0;
    DeleteCriticalSection(&crit->crit);
}
}
