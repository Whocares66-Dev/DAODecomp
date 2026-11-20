#include <stddef.h>
#include <wchar.h>
typedef int errno_t;
errno_t FID_conflict___sopen_helper(wchar_t*, int, int, int, int*, int);
#pragma optimize("ys", on)
#pragma optimize("y", off)
// FUNCTION: 0x00907095
errno_t _wsopen_s(int* fileHandle, wchar_t* filename, int openFlag, int shareFlag, int permissionFlag)
{
    errno_t result;
    result = FID_conflict___sopen_helper(filename, openFlag, shareFlag, permissionFlag, fileHandle, 1);
    return result;
}
