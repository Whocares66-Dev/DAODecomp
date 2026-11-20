#include <locale>
// Widens a character range through the secure virtual overload.
// FUNCTION: 0x00407890 std::ctype<wchar_t>::do_widen
std::ctype<wchar_t>* make_ctype() { return new std::ctype<wchar_t>; }
