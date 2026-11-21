#include <stddef.h>
extern int DAT_00C3EEE0;
extern "C" int* _errno();
extern "C" void _invalid_parameter(const wchar_t*, const wchar_t*, const wchar_t*, unsigned int, unsigned int);
extern "C" int _wcsnicmp_l(const wchar_t*, const wchar_t*, size_t, void*);
#pragma optimize("y", off)
#pragma optimize("s", on)
__forceinline int lower(wchar_t c) { return c < L'A' ? c : c > L'Z' ? c : c + 32; }
// FUNCTION: 0x008E888A
int _wcsnicmp(const wchar_t* s1, const wchar_t* s2, size_t count) {
 if (DAT_00C3EEE0 == 0) {
  int result = 0; if (count != 0) {
  if (!s1) { *_errno() = 22; _invalid_parameter(0,0,0,0,0); return 0x7fffffff; }
  if (!s2) { *_errno() = 22; _invalid_parameter(0,0,0,0,0); return 0x7fffffff; }
  wchar_t c1, c2;
  do {
   c1 = (wchar_t)lower(*s1);
   c2 = (wchar_t)lower(*s2);
   ++s1; ++s2;
  } while (--count && c1 && c1 == c2);
  result = c1 - c2; } return result;
 }
 return _wcsnicmp_l(s1,s2,count,0);
}

