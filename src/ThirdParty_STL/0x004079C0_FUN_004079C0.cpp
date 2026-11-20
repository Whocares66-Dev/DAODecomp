#include <locale>
// FUNCTION: 0x004079C0 std::ctype<wchar_t>::_Do_narrow_s
void Use(std::ctype<wchar_t>** out)
{
	*out = new std::ctype<wchar_t>(0);
}
