#include <locale>
// Initializes the wide-character codecvt facet when needed.
// FUNCTION: 0x00575BF0 std::codecvt<wchar_t,char,int>::_Getcat
size_t (__cdecl *force_getcat)(const std::locale::facet **) = &std::codecvt<wchar_t,char,int>::_Getcat;
