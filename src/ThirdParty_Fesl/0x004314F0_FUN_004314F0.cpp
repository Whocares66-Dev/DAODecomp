#include <string.h>
namespace Fesl { struct FeslDate { char pad[4]; signed char month; unsigned char day; unsigned short year; int SetDate(int, int, short); }; }
__forceinline void copy(char* dst, const char* src, int n) { if (!src) *dst = (char)(size_t)src; else strncpy(dst, src, n); }
// Copies the record fields and sets its date.
// FUNCTION: 0x004314F0
char* __fastcall FUN_004314F0(char* dst, void*, const char* src) {
 copy(dst, src, 0x80); copy(dst+0x80, src+0x80, 0x20); copy(dst+0xa0, src+0xa0, 0x80); copy(dst+0x120, src+0x120, 4); copy(dst+0x124, src+0x124, 4);
 const Fesl::FeslDate* date = (const Fesl::FeslDate*)(src+0x148);
 ((Fesl::FeslDate*)(dst+0x148))->SetDate(date->month, date->day, date->year);
 copy(dst+0x128, src+0x128, 0x20); dst[0x33c] = src[0x33c]; dst[0x33d] = src[0x33d];
 copy(dst+0x150, src+0x150, 0x33); copy(dst+0x183, src+0x183, 0x33); copy(dst+0x1b6, src+0x1b6, 0x80); copy(dst+0x236, src+0x236, 0x80); copy(dst+0x2b6, src+0x2b6, 0x40); copy(dst+0x2f6, src+0x2f6, 0x40); *(int*)(dst+0x338) = *(const int*)(src+0x338); return dst;
}
