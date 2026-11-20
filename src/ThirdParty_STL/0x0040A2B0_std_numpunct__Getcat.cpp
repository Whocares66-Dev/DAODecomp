#include <locale>
// Initializes the wide-character numpunct facet when needed.
// FUNCTION: 0x0040A2B0 std::numpunct<wchar_t>::_Getcat
size_t (__cdecl *force_getcat)(const std::locale::facet **) = &std::numpunct<wchar_t>::_Getcat;

