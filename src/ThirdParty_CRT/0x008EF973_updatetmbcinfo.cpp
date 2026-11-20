#include <windows.h>
#include <stdlib.h>
struct MbcInfo { long refcount; };
struct TidData { char pad[0x68]; MbcInfo* ptmbcinfo; void* ptlocinfo; int ownlocale; };
extern "C" TidData* __cdecl _getptd();
extern "C" void __cdecl _lock(int);
extern "C" void __cdecl _unlock(int);
extern "C" void __cdecl _amsg_exit(int);
extern int DAT_00C15B60;
extern MbcInfo* DAT_00C15A68;
extern MbcInfo DAT_00C15640;
#pragma optimize("s", on)
// FUNCTION: 0x008EF973
MbcInfo* __cdecl __updatetmbcinfo() {
    TidData* p = _getptd();
    MbcInfo* info;
    if ((p->ownlocale & DAT_00C15B60) && p->ptlocinfo) {
        info = p->ptmbcinfo;
    } else {
        _lock(13);
        __try {
            info = p->ptmbcinfo;
            if (info != DAT_00C15A68) {
                if (info && InterlockedDecrement(&info->refcount) == 0 && info != &DAT_00C15640)
                    free(info);
                p->ptmbcinfo = DAT_00C15A68;
                info = DAT_00C15A68;
                InterlockedIncrement(&info->refcount);
            }
        } __finally { _unlock(13); }
    }
    if (!info) _amsg_exit(32);
    return info;
}

