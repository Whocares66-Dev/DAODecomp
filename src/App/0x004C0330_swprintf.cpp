#include <stdarg.h>

typedef struct localeinfo_struct *_locale_t;
extern "C" int __cdecl _vswprintf_c_l(wchar_t *buffer, size_t count,
                                      const wchar_t *format, _locale_t locale,
                                      va_list args);

// FUNCTION: 0x004C0330
static int swprintf(wchar_t *buffer, size_t count, const wchar_t *format, ...) {
  va_list args;
  int ret;
  va_start(args, format);
  ret = _vswprintf_c_l(buffer, count, format, 0, args);
  va_end(args);
  return ret;
}

int EmitSwprintf(wchar_t *buf, size_t n, int value) {
  return swprintf(buf, n, L"%ld", value);
}
