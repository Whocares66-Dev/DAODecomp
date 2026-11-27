// Candidate for 0x004B5940 FUN_004B5940. Check: python tools/daocheck.py <this
// file> Put the declarations it needs above (classes, callees, globals), then
// the function.

#include <stdarg.h>
#include <stddef.h>

int __cdecl __vsnprintf_s(char *dst, size_t size, size_t maxCount,
                          const char *format, va_list args);

// Formatted write into a fixed buffer: vsnprintf_s with the buffer size as the
// maximum count.
// FUNCTION: 0x004B5940
int FUN_004B5940(char *buf, size_t size, const char *fmt, ...) {
  va_list args;
  va_start(args, fmt);
  int result = __vsnprintf_s(buf, size, size, fmt, args);
  va_end(args);
  return result;
}
