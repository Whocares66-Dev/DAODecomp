#include <windows.h>
#include <stdlib.h>
struct ThreadData { char pad[0x78]; void (__cdecl *terminateHandler)(); };
extern "C" ThreadData* __cdecl _getptd();
#pragma optimize("s", on)
// FUNCTION: 0x008EE5DE
void __cdecl terminate() {
    ThreadData* p = _getptd();
    if (p->terminateHandler) {
        __try { p->terminateHandler(); }
        __except(EXCEPTION_EXECUTE_HANDLER) { }
    }
    abort();
}
