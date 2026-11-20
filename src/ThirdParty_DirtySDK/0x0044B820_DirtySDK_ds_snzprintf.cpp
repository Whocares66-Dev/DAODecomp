#include <stddef.h>
#include <stdarg.h>
namespace DirtySDK {
int __cdecl FUN_008E5E6E(char* buffer, size_t count, const char* format, va_list args);
// FUNCTION: 0x0044B820
int ds_snzprintf(char* buffer, int count, const char* format, ...) {
    if (--count < 0) return 0;
    int max = count;
    va_list args;
    va_start(args, format);
    int result = FUN_008E5E6E(buffer, (size_t)max, format, args);
    va_end(args);
    if (result > max || result < 0) result = 0;
    buffer[result] = 0;
    return result;
}
}






