#include <stddef.h>
#include <wchar.h>
typedef int errno_t;
errno_t _mbstowcs_s_l(size_t*, wchar_t*, size_t, char*, size_t, void*);
#pragma optimize("ys", on)
#pragma optimize("y", off)
// FUNCTION: 0x008E66E9
errno_t mbstowcs_s(size_t* converted, wchar_t* dst, size_t size, char* src, size_t maxCount)
{
    errno_t result;
    result = _mbstowcs_s_l(converted, dst, size, src, maxCount, 0);
    return result;
}
