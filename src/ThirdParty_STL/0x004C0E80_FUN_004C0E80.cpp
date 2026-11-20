#include <wchar.h>
namespace ECBase { struct ECString { static const wchar_t s_emptyChars[]; }; }
namespace std { struct wstring { int pad[5]; unsigned length; int pad18; int pad1c; int compare(unsigned,unsigned,const wchar_t*,unsigned); int FUN_004C0E80(const wchar_t*); }; }
// Compares the string with a nullable wide string.
// FUNCTION: 0x004C0E80
int std::wstring::FUN_004C0E80(const wchar_t* value) {
 if (!value) value = ECBase::ECString::s_emptyChars;
 return compare(0, length, value, wcslen(value)) != 0;
}
