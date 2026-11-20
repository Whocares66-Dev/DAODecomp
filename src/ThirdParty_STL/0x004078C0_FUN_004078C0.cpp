#include <locale>

// Widens a char range into wchar_t via _Mbrtowc (std::ctype<wchar_t>::_Do_widen_s).
// FUNCTION: 0x004078C0 std::ctype<wchar_t>::_Do_widen_s
std::ctype<wchar_t> *dao_make_ctype()
{
	return new std::ctype<wchar_t>(0);
}
