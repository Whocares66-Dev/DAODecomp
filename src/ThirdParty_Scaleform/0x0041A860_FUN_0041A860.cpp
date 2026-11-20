#include <windows.h>
extern unsigned DAT_00BF0E28;
// Sets the option only when more than one processor is available.
// FUNCTION: 0x0041A860
void __fastcall FUN_0041A860(void* self, void*, unsigned value)
{
    if (DAT_00BF0E28 == 0xffffffff) {
        SYSTEM_INFO info;
        GetSystemInfo(&info);
        DAT_00BF0E28 = info.dwNumberOfProcessors;
    }
    *(unsigned*)((char*)self + 12) = DAT_00BF0E28 > 1 ? value : 0;
}
