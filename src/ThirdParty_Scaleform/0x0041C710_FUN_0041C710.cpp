#include <stdio.h>
#include <stddef.h>
int FUN_0041C590();
size_t __cdecl FUN_008E2484(const void* data, size_t size, size_t count, FILE* file);
class GFILEFile {
public:
    int pad0[6];
    FILE* file;
    int unk1C;
    int error;
    int state;
    size_t vfunction11(const void* data, size_t size);
};
// Reads data from the file and records a Scaleform error on a short read.
// FUNCTION: 0x0041C710
size_t GFILEFile::vfunction11(const void* data, size_t size) {
    if (state != 0 && state != 1) fflush(file);
    state = 1;
    size_t read = FUN_008E2484(data, 1, size, file);
    if ((int)read < (int)size) error = FUN_0041C590();
    return read;
}
