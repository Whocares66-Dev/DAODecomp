// Inline the VC8 CRT comparison on the traits function's argument slots.
#define __inline __forceinline
#define wmemcmp(left, right, count) CompareWideRange(\
    const wchar_t*& _S1, const wchar_t*& _S2, size_t& _N)
#include <wchar.h>
#undef wmemcmp
#undef __inline

#define wmemcmp CompareWideRange
#include <iosfwd>
#undef wmemcmp

// FUNCTION: 0x00413800 std::char_traits<wchar_t>::compare
extern int (*const compareWide)(const wchar_t*, const wchar_t*, size_t) =
    &std::char_traits<wchar_t>::compare;
