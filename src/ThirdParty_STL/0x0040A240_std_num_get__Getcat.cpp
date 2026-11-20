#include <locale>
#include <iterator>
// FUNCTION: 0x0040A240 std::num_get<wchar_t,std::istreambuf_iterator<wchar_t,std::char_traits<wchar_t>>>::_Getcat
size_t (__cdecl *force_getcat)(const std::locale::facet **) = &std::num_get<wchar_t, std::istreambuf_iterator<wchar_t, std::char_traits<wchar_t> > >::_Getcat;
