#include <stddef.h>
typedef int errno_t;
errno_t FID_conflict___sopen_helper(char*, int, int, int, int*, int);
#pragma optimize("ys", on)
#pragma optimize("y", off)
// FUNCTION: 0x0090593B
errno_t _sopen_s(int* fileHandle, char* filename, int openFlag, int shareFlag, int permissionFlag)
{
    errno_t result;
    result = FID_conflict___sopen_helper(filename, openFlag, shareFlag, permissionFlag, fileHandle, 1);
    return result;
}
