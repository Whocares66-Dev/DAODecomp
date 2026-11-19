#include <windows.h>

__declspec(dllimport) void* __cdecl NxGetCookingLib(unsigned int version);

extern int DAT_00C3EC28;

namespace NXU {
bool hasCookingLibrary();
}

// FUNCTION: 0x008D8940
bool NXU::hasCookingLibrary()
{
    bool result = true;
    if (DAT_00C3EC28 == 0) {
        DAT_00C3EC28 = (int)NxGetCookingLib(0x2080100);
        if (DAT_00C3EC28 == 0) {
            result = false;
        }
    }
    return result;
}
