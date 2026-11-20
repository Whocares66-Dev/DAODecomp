#include <stdio.h>
int FUN_0041C590();
struct GFILEFile {
    char pad0[0x18]; FILE* file; int unk1c; int cachedPosition;
    __int64 vfunction6();
};
// FUNCTION: 0x0041C630
__int64 GFILEFile::vfunction6() {
    int position = ftell(file);
    if (position < 0) cachedPosition = FUN_0041C590();
    return position;
}

