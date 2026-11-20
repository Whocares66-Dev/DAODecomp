#include <windows.h>
// Stores the second value and atomically exchanges the first.
// FUNCTION: 0x00918B60
void __fastcall FUN_00918B60(LONG* object, int, LONG value, int other) {
    object[37] = other;
    InterlockedExchange(&object[36], value);
}
