#include <xstring>
// Complete the game-specific comparison omitted from the wide-string specialization.
#define replace(...) replace(__VA_ARGS__); int FUN_004C0E80(const wchar_t*)
#include "ECBase/ECString.h"
#undef replace
// Compares the string with a nullable wide string.
// FUNCTION: 0x004C0E80
int std::wstring::FUN_004C0E80(const wchar_t* value) {
 if (!value) value = ECBase::ECString::s_emptyChars;
 return compare(0, _Mysize, value, wcslen(value)) != 0;
}
