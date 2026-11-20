#include <stdio.h>
#include <stddef.h>
int FUN_0041C590();
class GFILEFile {
public:
    int pad0[6];
    FILE* file;
    int unk1C;
    int error;
    int state;
    size_t FUN_0041C6B0(const void* data, size_t size);
};
// Writes data to the file and records a Scaleform error on a short write.
// FUNCTION: 0x0041C6B0
size_t GFILEFile::FUN_0041C6B0(const void* data, size_t size) {
    if (state != 0 && state != 2) fflush(file);
    state = 2;
    size_t written = fwrite(data, 1, size, file);
    if ((int)written < (int)size) error = FUN_0041C590();
    return written;
}
