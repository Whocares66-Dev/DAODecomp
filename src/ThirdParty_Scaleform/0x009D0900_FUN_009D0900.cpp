#include <string.h>
// Compares the stored 76-byte value with the supplied value.
// FUNCTION: 0x009D0900
bool __fastcall FUN_009D0900(void* self, void*, const void* value) {
    if (!((const void**)self)[0x58 / sizeof(void*)]) return false;
    return memcmp(((const void**)self)[0x58 / sizeof(void*)], value, 0x4c) == 0;
}
