#include <windows.h>
namespace DirtySDK {
struct NetCrit { int unk0; int unk4; int unk8; CRITICAL_SECTION crit; };
extern NetCrit g_netCrit;
// FUNCTION: 0x00444A00
void NetCritInit(NetCrit* crit, char* name) {
    if (!crit) crit = &g_netCrit;
    crit->unk0 = 0;
    crit->unk4 = 0;
    crit->unk8 = 0;
    InitializeCriticalSection(&crit->crit);
}
}
