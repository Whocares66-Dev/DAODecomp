#include <locale>
// Returns the wide-character codecvt facet for a locale.
// FUNCTION: 0x00575F30 std::use_facet
const std::codecvt<wchar_t,char,int>& (__cdecl *force_facet)(const std::locale&) = &std::use_facet<std::codecvt<wchar_t,char,int> >;
