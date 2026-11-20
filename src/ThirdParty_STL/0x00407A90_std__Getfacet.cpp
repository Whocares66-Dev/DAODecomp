#include <locale>
// Initializes the wide-character ctype facet when needed.
// FUNCTION: 0x00407A90 std::ctype<wchar_t>::_Getcat
size_t (__cdecl *force_getcat)(const std::locale::facet **) = &std::ctype<wchar_t>::_Getcat;
