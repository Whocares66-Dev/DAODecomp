#include <stddef.h>
struct RCPtr { char* ptr; void FUN_0090F6E0(const char*); };
int __cdecl FUN_0090B0D0(char*, size_t, const char*, ...);
char* __cdecl FUN_009B2B50(int, RCPtr*, int);
__forceinline bool IsNan(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return (u.q & 0x7ff0000000000000ULL) == 0x7ff0000000000000ULL && (u.q & 0xfffffffffffffULL) != 0; }
__forceinline bool IsPosInf(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return u.q == 0x7ff0000000000000ULL; }
__forceinline bool IsNegInf(double value) { union { double d; unsigned __int64 q; } u; u.d=value; return u.q == 0xfff0000000000000ULL; }
// Formats a number into a reference-counted string for the requested radix.
// FUNCTION: 0x009B2E20
char* FUN_009B2E20(double value, RCPtr* result, int radix) {
 char fmt[20]; char buf[129];
 const char* format;
 if (radix > 0) format = "%.14g";
 else { FUN_0090B0D0(fmt, 20, "%%.%dg", radix >= -14 ? -radix : 14); format = fmt; radix = 10; }
 if (IsNan(value)) result->FUN_0090F6E0("NaN");
 else if (IsPosInf(value)) result->FUN_0090F6E0("Infinity");
 else if (IsNegInf(value)) result->FUN_0090F6E0("-Infinity");
 else {
  switch(radix) {
   case 10: FUN_0090B0D0(buf, 129, format, value); break;
   case 2: case 8: case 16: return FUN_009B2B50((int)value, result, radix);
  }
  result->FUN_0090F6E0(buf);
 }
 return result->ptr + 12;
}
