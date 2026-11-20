#include <string.h>
// Copies seven words after clearing the destination's first six words.
// FUNCTION: 0x00442DA0
void __fastcall FUN_00442DA0(void* object, void*, const int* source) {
    int* d = (int*)((char*)object + 8);
    int z = 0;
    if (d != (int*)z) {
        d[0]=z; d[1]=z; d[2]=z; d[3]=z; d[4]=z; d[5]=z;
    }
    if (source != (int*)z) memcpy(d, source, 28);
}
