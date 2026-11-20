#include <windows.h>

extern long DAT_00C15088;
extern CRITICAL_SECTION DAT_00C3EC78[];
extern CRITICAL_SECTION DAT_00C3ECD8;
void __cdecl FUN_008E0D5A(LPCRITICAL_SECTION section);

namespace std {
class _Init_locks {
public:
    _Init_locks();
};
}

#pragma optimize("s", on)
// Initializes the shared critical sections on the first lock initializer.
// FUNCTION: 0x008DFF89
std::_Init_locks::_Init_locks() {
    if (InterlockedIncrement(&DAT_00C15088) == 0) {
        CRITICAL_SECTION* section = DAT_00C3EC78;
        do {
            FUN_008E0D5A(section);
            ++section;
        } while ((int)section < (int)&DAT_00C3ECD8);
    }
}


