#include <wchar.h>
bool __cdecl WideEqualNoCase(const wchar_t*, const wchar_t*, unsigned);
namespace ECBase { class ECString { public:
 int unk0; void* data4; int unk8, unkC, unk10; unsigned unk14, capacity18;
 static wchar_t s_emptyChars[];
 bool EqualsNoCase(const wchar_t* s, unsigned count);
}; }
// FUNCTION: 0x004C0B60
bool ECBase::ECString::EqualsNoCase(const wchar_t* s, unsigned count)
{
 if (!s) s = s_emptyChars;
 unsigned len = unk14;
 unsigned n = count;

 if (len < n) {
   if (len == wcslen(s)) n = len; else return false;

 } else {
   if (wcslen(s) < n) return false;

 }
 const wchar_t* a;
 if (capacity18 >= 8) a = (const wchar_t*)data4; else a = (const wchar_t*)&data4;
 return WideEqualNoCase(a, s, n);
}




